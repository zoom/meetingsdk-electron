#!/bin/sh
# Finalize an app's FIPS configuration without changing its provider binary.
set -eu

usage() {
    echo "Usage: sh $0 --app Customer.app --identity <certificate-SHA1> [--output Customer-FIPS.app]"
    echo "Xcode: sh $0 --app <built-app> --build-phase [--work-dir <directory>]"
    echo "Check: sh $0 --app Customer.app --verify-only"
    echo "Advanced: --module <fips.dylib> --out <fipsmodule.cnf> [--verify-only]"
    echo "Options: --sdk-root <libs directory> --arch arm64|x86_64 --work-dir <directory>"
    echo "App mode creates a copy and signs only its outer app. Build-phase mode leaves final signing to Xcode."
}

fail() { echo "error: $*" >&2; exit 1; }
script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd -P)
sdk_root=$script_dir
module_path=
config_path=
target_arch=
work_dir=
verify_only=false
app_path=
identity=
output_path=
build_phase=false
while [ "$#" -gt 0 ]; do
    case "$1" in
        --module|--out|--arch|--sdk-root|--work-dir|--app|--identity|--output)
            [ "$#" -ge 2 ] && [ -n "$2" ] || fail "Missing value for $1"
            case "$1" in
                --module) module_path=$2 ;;
                --out) config_path=$2 ;;
                --arch) target_arch=$2 ;;
                --sdk-root) sdk_root=$2 ;;
                --work-dir) work_dir=$2 ;;
                --app) app_path=$2 ;;
                --identity) identity=$2 ;;
                --output) output_path=$2 ;;
            esac
            shift 2 ;;
        --verify-only) verify_only=true; shift ;;
        --build-phase) build_phase=true; shift ;;
        --help|-h) usage; exit 0 ;;
        *) usage >&2; fail "Unknown option: $1" ;;
    esac
done
case "$target_arch" in
    ""|arm64|x86_64) ;;
    *) fail "Unsupported architecture: $target_arch" ;;
esac
sdk_root=$(CDPATH= cd -- "$sdk_root" && pwd -P)
reject_symlink_parents() {
    directory=$(dirname -- "$1")
    while [ "$directory" != . ] && [ "$directory" != / ]; do
        # These are fixed macOS system aliases, not app-controlled directories.
        case "$directory" in /tmp|/var) break ;; esac
        [ ! -L "$directory" ] || fail "FIPS path directories must not be symlinks: $directory"
        directory=$(dirname -- "$directory")
    done
}
if [ -n "$app_path" ]; then
    [ -z "$module_path" ] && [ -z "$config_path" ] || fail "Do not combine --app with --module/--out"
    reject_symlink_parents "$app_path"
    [ -d "$app_path" ] && [ ! -L "$app_path" ] || fail "App must be a directory, not a symlink"
    app_path=$(CDPATH= cd -- "$app_path" && pwd -P)
    case "$app_path" in *.app) ;; *) fail "Expected an .app bundle" ;; esac
    module_path="$app_path/Contents/Frameworks/fips.dylib"
    config_path="$app_path/Contents/Resources/fipsmodule.cnf"
    if [ "$build_phase" = true ]; then
        [ "$verify_only" = false ] && [ -z "$identity$output_path" ] || fail "Build-phase mode does not accept signing/output/verify options"
        [ -n "${TARGET_BUILD_DIR:-}" ] && [ -n "${WRAPPER_NAME:-}" ] || fail "--build-phase must run inside Xcode"
        built_app=$(CDPATH= cd -- "$TARGET_BUILD_DIR/$WRAPPER_NAME" && pwd -P)
        [ "$built_app" = "$app_path" ] || fail "Build-phase mode may only update the current Xcode product"
        [ "${CODE_SIGNING_ALLOWED:-YES}" != NO ] || fail "Enable Xcode app signing before using build-phase mode"
    elif [ "$verify_only" = true ]; then
        [ -z "$identity$output_path" ] || fail "Verification does not sign or copy apps"
    else
        [ -n "$identity" ] || fail "Select a signing certificate with --identity (security find-identity -v -p codesigning)"
        case "$identity" in
            -) echo "Warning: ad-hoc output is for a ZOOM_DEBUG SDK only." >&2 ;;
            *)
                [ "${#identity}" -eq 40 ] || fail "--identity must be the certificate's 40-character SHA1 fingerprint"
                case "$identity" in *[!0-9A-Fa-f]*) fail "Invalid certificate fingerprint" ;; esac ;;
        esac
        [ -f "$module_path" ] && [ ! -L "$module_path" ] || fail "App is missing its final signed fips.dylib"
        if [ -z "$output_path" ]; then output_path="${app_path%.app}-FIPS.app"; fi
        case "$output_path" in *.app) ;; *) fail "Output must be an .app path" ;; esac
        reject_symlink_parents "$output_path"
        output_parent=$(CDPATH= cd -- "$(dirname -- "$output_path")" && pwd -P)
        output_path="$output_parent/$(basename -- "$output_path")"
        [ ! -e "$output_path" ] && [ ! -L "$output_path" ] || fail "Output already exists; choose a new --output path"
        case "$output_path/" in "$app_path/"*) fail "Output must be outside the source app" ;; esac
        /usr/bin/ditto "$app_path" "$output_path"
        # Keep failures in the working copy for inspection; never alter the source app.
        echo "Working copy: $output_path (do not use it unless final verification succeeds)"
        set -- --sdk-root "$sdk_root" --module "$output_path/Contents/Frameworks/fips.dylib" --out "$output_path/Contents/Resources/fipsmodule.cnf"
        if [ -n "$target_arch" ]; then set -- "$@" --arch "$target_arch"; fi
        if [ -n "$work_dir" ]; then set -- "$@" --work-dir "$work_dir"; fi
        /bin/sh "$script_dir/update_fips_cnf.sh" "$@"
        provider_before=$(/usr/bin/shasum -a 256 "$output_path/Contents/Frameworks/fips.dylib")
        /usr/bin/codesign --force --sign "$identity" \
            --preserve-metadata=identifier,entitlements,requirements,flags,runtime "$output_path"
        [ "$provider_before" = "$(/usr/bin/shasum -a 256 "$output_path/Contents/Frameworks/fips.dylib")" ] || fail "Provider changed during app signing"
        /usr/bin/codesign --verify --deep --strict --all-architectures "$output_path"
        if [ "$identity" != - ]; then
            app_team=$(/usr/bin/codesign -dv --verbose=4 "$output_path" 2>&1 | /usr/bin/sed -n 's/^TeamIdentifier=//p')
            module_team=$(/usr/bin/codesign -dv --verbose=4 "$output_path/Contents/Frameworks/fips.dylib" 2>&1 | /usr/bin/sed -n 's/^TeamIdentifier=//p')
            [ -n "$app_team" ] && [ "$app_team" != 'not set' ] && [ "$app_team" = "$module_team" ] || fail "App and fips.dylib must be signed by the same Apple team; finish embedded-library signing first"
            /usr/bin/codesign --verify --strict --all-architectures -R='anchor apple generic' "$output_path"
            /usr/bin/codesign --verify --strict --all-architectures -R='anchor apple generic' "$output_path/Contents/Frameworks/fips.dylib"
        fi
        /bin/sh "$script_dir/update_fips_cnf.sh" "$@" --verify-only
        echo "FIPS configuration and final app signature verified: $output_path"
        exit 0
    fi
else
    [ "$build_phase" = false ] && [ -z "$identity$output_path" ] || fail "App/signing options require --app"
fi
[ -n "$module_path" ] && [ -n "$config_path" ] || { usage >&2; exit 2; }
reject_symlink_parents "$module_path"
reject_symlink_parents "$config_path"
[ -f "$module_path" ] && [ ! -L "$module_path" ] || fail "Provider must be a regular file: $module_path"
[ "$(basename -- "$module_path")" = fips.dylib ] || fail "The SDK provider must be named fips.dylib"
[ ! -L "$config_path" ] || fail "Config output must not be a symlink: $config_path"
if [ -e "$config_path" ]; then
    [ -f "$config_path" ] || fail "Config output must be a regular file: $config_path"
    [ ! "$module_path" -ef "$config_path" ] || fail "Provider and config must be different files"
fi
/usr/bin/codesign --verify --strict --all-architectures "$module_path"
module_archs=" $(/usr/bin/lipo -archs "$module_path") "
toolchain_supports() {
    candidate=$1
    case "$module_archs" in *" $candidate "*) ;; *) return 1 ;; esac
    candidate_dir="$sdk_root/openssl/$candidate/bin"
    if [ ! -d "$candidate_dir" ] && [ -d "$sdk_root/openssl/bin" ]; then
        candidate_dir="$sdk_root/openssl/bin"
    fi
    for binary in openssl libssl.3.dylib libcrypto.3.dylib; do
        [ -f "$candidate_dir/$binary" ] || return 1
        binary_archs=" $(/usr/bin/lipo -archs "$candidate_dir/$binary") " || return 1
        case "$binary_archs" in *" $candidate "*) ;; *) return 1 ;; esac
    done
    [ -x "$candidate_dir/openssl" ] || return 1
    tool_dir=$candidate_dir
}
host_arch=$(/usr/bin/uname -m)
# Prefer native ARM tools even when invoked from a Rosetta shell.
if [ "$host_arch" = x86_64 ] && [ "$(/usr/sbin/sysctl -n hw.optional.arm64 2>/dev/null || true)" = 1 ]; then
    host_arch=arm64
fi
if [ -z "$target_arch" ]; then
    if toolchain_supports "$host_arch"; then
        target_arch=$host_arch
    elif [ "$host_arch" = arm64 ] && toolchain_supports x86_64; then
        target_arch=x86_64
    else
        fail "No compatible module/toolchain for this Mac; use matching tools and a compatible build machine"
    fi
else
    [ "$host_arch" = arm64 ] || [ "$target_arch" = "$host_arch" ] || fail "This Mac cannot execute $target_arch self-tests"
    toolchain_supports "$target_arch" || fail "Incomplete or mismatched OpenSSL toolchain for $target_arch"
fi
run_fipsinstall() {
    # Configure the loader after arch/env starts; ignore machine-wide OpenSSL config.
    /usr/bin/arch "-$target_arch" /usr/bin/env \
        "DYLD_LIBRARY_PATH=$tool_dir" OPENSSL_CONF=/dev/null \
        "OPENSSL_MODULES=$(dirname -- "$module_path")" \
        "$tool_dir/openssl" fipsinstall "$@"
}
module_digest=$(/usr/bin/shasum -a 256 "$module_path")
if [ "$verify_only" = true ]; then
    [ -f "$config_path" ] || fail "FIPS config is missing: $config_path"
    run_fipsinstall -module "$module_path" -in "$config_path" -verify
    [ "$module_digest" = "$(/usr/bin/shasum -a 256 "$module_path")" ] || fail "Provider changed during verification"
    echo "FIPS config verified for $target_arch."
    exit 0
fi

config_dir=$(dirname -- "$config_path")
mkdir -p -- "$config_dir"
config_dir=$(CDPATH= cd -- "$config_dir" && pwd -P)
config_path="$config_dir/$(basename -- "$config_path")"
if [ -z "$work_dir" ]; then work_dir=$config_dir; fi
[ ! -L "$work_dir" ] || fail "Work directory must not be a symlink"
mkdir -p -- "$work_dir"
work_dir=$(CDPATH= cd -- "$work_dir" && pwd -P)
# Keep scratch files on the destination volume for atomic replacement.
[ "$(/usr/bin/stat -f %d "$work_dir")" = "$(/usr/bin/stat -f %d "$config_dir")" ] || fail "Work directory must share the cnf volume for atomic replacement"
temp_dir=$(mktemp -d "$work_dir/.fipsmodule.XXXXXX")
cleanup() {
    rm -f -- "$temp_dir/fipsmodule.cnf"
    rmdir -- "$temp_dir"
}
trap cleanup EXIT
trap 'exit 129' HUP
trap 'exit 130' INT
trap 'exit 143' TERM
generated_config="$temp_dir/fipsmodule.cnf"
run_fipsinstall \
    -no_conditional_errors -ems_check -no_drbg_truncated_digests \
    -self_test_onload -module "$module_path" -out "$generated_config"
[ -s "$generated_config" ] && [ ! -L "$generated_config" ] || fail "OpenSSL did not generate a regular nonempty cnf"
run_fipsinstall \
    -module "$module_path" -in "$generated_config" -verify
[ "$module_digest" = "$(/usr/bin/shasum -a 256 "$module_path")" ] || fail "Provider changed during finalization"
chmod 644 "$generated_config"
mv -f -- "$generated_config" "$config_path"
echo "FIPS config updated for $target_arch: $config_path"
if [ "$build_phase" = true ]; then
    echo "Xcode must sign the outer app after this phase."
else
    echo "The outer app must be signed after this update; leave fips.dylib unchanged."
fi
