#ifndef ZUI_CALLBACK_H_
#define ZUI_CALLBACK_H_

#include <cstddef>
#include <exception>
#include <functional>
#include <new>
#include <type_traits>
#include <utility>

namespace zui {

// Copyable type-erased callback with inline storage for small captures.
// The target must be copyable, matching std::function's ownership model.
template <typename Signature>
class Callback;

template <typename Result, typename... Args>
class Callback<Result(Args...)>
{
  // Keep the erased target in an ordinary pointer slot. The previous inline
  // byte buffer overlaid a live union member with arbitrary callable objects;
  // copying captured shared_ptr targets through that storage caused access
  // violations in optimized client builds.
  struct Storage {
    void* pointer;
    Storage() noexcept : pointer(nullptr) {}
  };

  struct Operations {
    Result (*invoke)(Storage&, Args&&...);
    void (*copy)(const Storage&, Storage&);
    void (*move)(Storage&, Storage&) noexcept;
    void (*destroy)(Storage&) noexcept;
  };

  template <typename F> static F* Get(Storage& s) noexcept {
    return static_cast<F*>(s.pointer);
  }
  template <typename F> static const F* Get(const Storage& s) noexcept {
    return static_cast<const F*>(s.pointer);
  }
  template <typename F> static Result Invoke(Storage& s, Args&&... args) {
    if constexpr (std::is_void<Result>::value) std::invoke(*Get<F>(s), std::forward<Args>(args)...);
    else return std::invoke(*Get<F>(s), std::forward<Args>(args)...);
  }
  template <typename F> static void Copy(const Storage& src, Storage& dst) {
    dst.pointer = new F(*Get<F>(src));
  }
  template <typename F> static void Move(Storage& src, Storage& dst) noexcept {
    dst.pointer = src.pointer;
    src.pointer = nullptr;
  }
  template <typename F> static void Destroy(Storage& s) noexcept {
    delete Get<F>(s);
    s.pointer = nullptr;
  }
  template <typename F> static const Operations* Ops() noexcept {
    static const Operations value{&Invoke<F>, &Copy<F>, &Move<F>, &Destroy<F>};
    return &value;
  }
  template <typename F, typename Source> void Assign(Source&& source) {
    using Value = typename std::decay<F>::type;
    static_assert(std::is_copy_constructible<Value>::value, "Callback target must be copyable");
    storage_.pointer = new Value(std::forward<Source>(source));
    operations_ = Ops<Value>();
  }
  void Reset() noexcept {
    if (operations_) { operations_->destroy(storage_); operations_ = nullptr; }
  }
  void MoveFrom(Callback& other) noexcept {
    if (other.operations_) {
      operations_ = other.operations_;
      operations_->move(other.storage_, storage_);
      other.operations_ = nullptr;
    }
  }

 public:
  Callback() noexcept = default;
  Callback(std::nullptr_t) noexcept {}
  template <typename F, typename Value = typename std::decay<F>::type,
            typename std::enable_if<!std::is_same<Value, Callback>::value &&
              std::is_invocable_r<Result, Value&, Args...>::value, int>::type = 0>
  Callback(F&& f) {
    if constexpr (std::is_same<Value, std::function<Result(Args...)>>::value) {
      if (f) Assign<F>(std::forward<F>(f));
    } else if constexpr (std::is_pointer<Value>::value &&
                  std::is_function<typename std::remove_pointer<Value>::type>::value) {
      if (f) Assign<F>(std::forward<F>(f));
    } else {
      Assign<F>(std::forward<F>(f));
    }
  }
  Callback(const std::function<Result(Args...)>& f) {
    if (f) Assign<const std::function<Result(Args...)>&>(f);
  }
  Callback(const Callback& other) : operations_(other.operations_) {
    if (operations_) operations_->copy(other.storage_, storage_);
  }
  Callback(Callback&& other) noexcept { MoveFrom(other); }
  ~Callback() { Reset(); }
  Callback& operator=(const Callback& other) {
    if (this != &other) { Callback copy(other); *this = std::move(copy); }
    return *this;
  }
  Callback& operator=(Callback&& other) noexcept {
    if (this != &other) { Reset(); MoveFrom(other); }
    return *this;
  }
  Callback& operator=(std::nullptr_t) noexcept { Reset(); return *this; }
  explicit operator bool() const noexcept { return operations_ != nullptr; }
  Result operator()(Args... args) const {
    if (!operations_) {
#if defined(__cpp_exceptions) || defined(_CPPUNWIND)
      throw std::bad_function_call();
#else
      std::terminate();
#endif
    }
    if constexpr (std::is_void<Result>::value) operations_->invoke(storage_, std::forward<Args>(args)...);
    else return operations_->invoke(storage_, std::forward<Args>(args)...);
  }

 private:
  const Operations* operations_ = nullptr;
  mutable Storage storage_;
};

} // namespace zui
#endif
