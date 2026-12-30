//v2 framework preload js code 
//@preload-js-version 7.0.0.0
//@supported-client-version [7.0.0,7.1.0)

try {
;(function () {
    'use strict';
    if (window.__ZM_INTERNALS__) {
        return;
    }

    const stringifyIpcMessage = JSON.stringify;
    const isArrayBuffer = Function.prototype[Symbol.hasInstance].bind(ArrayBuffer);
    const isArrayBufferView = ArrayBuffer.isView;
    const isArray = Array.isArray;

    if (!window.__ZM_INTERNALS__) {
        Object.defineProperty(window, '__ZM_INTERNALS__', {
            value: {}
        });
    }

    __ZM_IPC_FUNCTION__

    const PERFORMANCE_ENABLED = "__ZM_PERFORMANCE_ENABLED__" === "true";

    const UTILS = (function () {
        function generateUID() {
            return window.crypto.getRandomValues(new Uint32Array(1))[0];
        }
        

        function randomString(length) {
            var chars = 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789';
            var result = '';
            for (var i = 0; i < length; i++) {
                var randomIndex = Math.floor(Math.random() * chars.length);
                result += chars.charAt(randomIndex);
            }
            return result;
        }

        const inIframe = window.self !== window.top;
        function isInIframe() {
            return inIframe;
        }

        return {
            generateUID,
            randomString,
            isInIframe
        };
    })();

    const isFromIframe = UTILS.isInIframe();

    const RESERVED_OPTION_KEYS = [
        'frameId', 'randomFrameId',
        'internalFrameId', 'subFrameUrl', 'topFrameOrigin'
    ];

    // Caller objects may be Proxies whose traps return different values on each access.
    // These helpers read every own property once into fresh null-prototype objects, so
    // the checks and the data that gets serialized are the same data.
    // Nesting is capped at SNAPSHOT_MAX_DEPTH. A cyclic reference reaches the cap and
    // throws RangeError, so no visited-set is needed.
    const SNAPSHOT_MAX_DEPTH = 16;
    const dateGetTime = Date.prototype.getTime;
    const dateToISOString = Date.prototype.toISOString;
    const arrayBufferByteLength = Object.getOwnPropertyDescriptor(ArrayBuffer.prototype, 'byteLength').get;
    const mapSizeGetter = Object.getOwnPropertyDescriptor(Map.prototype, 'size').get;
    const mapForEach = Map.prototype.forEach;

    function isBrandOf(getter, value) {
        try {
            getter.call(value);
            return true;
        } catch (e) {
            return false;
        }
    }

    // Reads one own property without running getters.
    function readOwnData(obj, key) {
        if (obj === null || (typeof obj !== 'object' && typeof obj !== 'function')) return undefined;
        const desc = Object.getOwnPropertyDescriptor(obj, key);
        return desc && 'value' in desc ? desc.value : undefined;
    }

    // Returns a plain copy of `value`. Functions and symbols are dropped, as JSON drops them.
    function snapshotValue(value, depth) {
        if (value === null) return null;
        switch (typeof value) {
            case 'string':
            case 'boolean':
                return value;
            case 'number':
                return Number.isFinite(value) ? value : null;
            case 'object':
                break;
            case 'bigint':
                throw new TypeError('BigInt values cannot be sent over IPC');
            default:
                return undefined;
        }
        if (depth >= SNAPSHOT_MAX_DEPTH) throw new RangeError('IPC payload is nested too deeply');
        if (isBrandOf(dateGetTime, value)) {
            return Number.isNaN(dateGetTime.call(value)) ? null : dateToISOString.call(value);
        }
        if (ArrayBuffer.isView(value) && value instanceof Uint8Array) {
            return Array.prototype.slice.call(value);
        }
        if (isBrandOf(arrayBufferByteLength, value)) {
            return Array.prototype.slice.call(new Uint8Array(value));
        }
        if (isBrandOf(mapSizeGetter, value)) {
            const out = Object.create(null);
            mapForEach.call(value, (v, k) => {
                if (typeof k === 'string' || typeof k === 'number' || typeof k === 'boolean') {
                    out[String(k)] = snapshotValue(v, depth + 1);
                }
            });
            return out;
        }
        if (Array.isArray(value)) {
            const out = [];
            const length = readOwnData(value, 'length');
            for (let i = 0; i < length; i++) {
                const item = snapshotValue(readOwnData(value, i), depth + 1);
                out.push(item === undefined ? null : item);
            }
            return out;
        }
        const out = Object.create(null);
        for (const key of Reflect.ownKeys(value)) {
            if (typeof key !== 'string') continue;
            const desc = Object.getOwnPropertyDescriptor(value, key);
            if (!desc || !desc.enumerable || !('value' in desc)) continue;
            const item = snapshotValue(desc.value, depth + 1);
            if (item !== undefined) out[key] = item;
        }
        return out;
    }

    // Null-prototype copy of options. Returns null when options has its own toJSON or
    // __proto__ key; the caller then refuses the request.
    function snapshotOptions(options) {
        const out = Object.create(null);
        if (options === null || typeof options !== 'object') return out;
        for (const key of Reflect.ownKeys(options)) {
            if (typeof key !== 'string') continue;
            if (key === 'toJSON' || key === '__proto__') return null;
            const desc = Object.getOwnPropertyDescriptor(options, key);
            if (!desc || !desc.enumerable || !('value' in desc)) continue;
            const item = snapshotValue(desc.value, 1);
            if (item !== undefined) out[key] = item;
        }
        return out;
    }

    const CALLBACK_MODULE = (function () {
        const callbacks = new Map();

        function registerCallback(callback, once = false, desc = '', frameId = null) {
            const identifier = UTILS.generateUID();

            const wrapper = (data) => {
                if (once) {
                    unregisterCallback(identifier);
                }
                return callback && callback(data);
            };

            callbacks.set(identifier, { fn: wrapper, desc: desc || '', frameId });

            return identifier;
        }

        function unregisterCallback(id) {
            callbacks.delete(id);
        }

        function runCallback(id, data) {
            const entry = callbacks.get(id);

            if (entry && entry.fn) {
                entry.fn(data);
            }
        }

        function getCallbacksInfo() {
            const out = [];
            callbacks.forEach((entry, id) => {
                out.push({ id: id, desc: entry.desc, frameId: entry.frameId });
            });
            return out;
        }

        return {
            registerCallback,
            unregisterCallback,
            runCallback,
            getCallbacksInfo
        };
    })();

    const IPC_MODULE = (function () {
        const __ZM_INVOKE_KEY__ = "__ZM_INVOKE_KEY__VALUE__";
        const __ZM_ALLOWED_DOMAINS__ = "^((https|http|zoomus|zoommtg|zoomroom|zoomrooms)://)?([a-zA-Z0-9._-]+\\.)?(zoom\\.us|zoomconnector\\.com|zoom\\.com(\\.cn)?|meetzoom\\.net|zoom\\.cn)(/.*)?$|^((https|http|zoomus|zoommtg|zoomroom|zoomrooms)://)?([a-zA-Z0-9._-]+\\.)?(zoomdev\\.us|zoomdev\\.de)(/.*)?$|^((https|http|zoomus|zoommtg|zoomroom|zoomrooms)://)?([a-zA-Z0-9._-]+\\.)?(zoomgov)\\.(com|mil)(/.*)?$|^((https|http|zoomus|zoommtg|zoomroom|zoomrooms)://)?([a-zA-Z0-9._-]+\\.)?(zipow|zoomgovdev|zoommildev)\\.com(/.*)?$|^((https|http|zoomus|zoommtg|zoomroom|zoomrooms)://)?([a-zA-Z0-9._-]+\\.)?(dog|dg01web|dg01www3)\\.zoom\\.us(/.*)?$|^((https|http|zoomus|zoommtg|zoomroom|zoomrooms)://)?([a-zA-Z0-9._-]+\\.)?(zoomdev|zoom)\\.com\\.cn(/.*)?$|^https://private[a-zA-Z0-9-]*\\.[a-zA-Z0-9-]+\\.(zoomonprem|zoomdevonprem)\\.com(/.*)?$|^(https?://)?([a-zA-Z0-9._-]+\\.)?localhost(/.*)?$";
        let __ZM_ALLOWED_DOMAINS_REGEXP__ = null;
        let  inWebView = true;
        const FRAME_IPC_MODE = {
            NONE: 'none',
            DIRECT: 'direct',
            PROXY: 'proxy',
            DIRECT_OVER_PROXY: 'direct_over_proxy'
        };

        function isZoomDomain(url) {
            try {
                if (!__ZM_ALLOWED_DOMAINS_REGEXP__) {
                    __ZM_ALLOWED_DOMAINS_REGEXP__ = new RegExp(__ZM_ALLOWED_DOMAINS__);
                }
                var currentUrl = (typeof url === 'string' && url !== '')
                    ? url
                    : (window.location.href || document.URL);
                return __ZM_ALLOWED_DOMAINS_REGEXP__.test(currentUrl);
            } catch (e) {
                return false;
            }
        }

        function isInWebView() {
            return inWebView;
        }

        async function checkConnection() {
            try {
                await window.__ZM_INTERNALS__.invoke('unifywebview', 'api', 'checkConnection', {}, { hybridIpcMode:"webview"})
                if (window.__ZM_INTERNALS__.setIpcReady) {
                    window.__ZM_INTERNALS__.setIpcReady(true);
                }
            }
            catch (error) {
                console.log('checkConnection error:', error)
            }
        }
      
        let frameIPCMode = FRAME_IPC_MODE.NONE;
        let randomFrameId = UTILS.randomString(16);
        
        function setFrameIPCMode(mode) {
            if (!UTILS.isInIframe())
            {
                return false;
            }
            if (mode === FRAME_IPC_MODE.DIRECT) {
                frameIPCMode = FRAME_IPC_MODE.DIRECT_OVER_PROXY;
            } else {
                frameIPCMode = FRAME_IPC_MODE.PROXY;
            }
            return true;
        }
        setFrameIPCMode(FRAME_IPC_MODE.DIRECT);
        
        function processIpcMessage(message) {
            if (isArrayBuffer(message) || isArrayBufferView(message) || isArray(message)) {
                return { data: message };
            }

            const data = stringifyIpcMessage(message, (_k, val) => {
                if (val === message || typeof val !== 'object') {
                    return val;
                }
                if (val instanceof Map) {
                    return Object.fromEntries(val.entries());
                } else if (val instanceof Uint8Array) {
                    return Array.from(val);
                } else if (val instanceof ArrayBuffer) {
                    return Array.from(new Uint8Array(val));
                }

                return val;
            });

            return { data };
        }

        function sendIpcMessage(message) {
            const options = snapshotOptions(readOwnData(message, 'options'));
            if (options === null) {
                return false;
            }
            if (this !== IPC_MODULE) {
                const callerOptions = options;
                if (callerOptions && typeof callerOptions === 'object') {
                    for (const key of RESERVED_OPTION_KEYS) {
                        if (Object.prototype.hasOwnProperty.call(callerOptions, key)) {
                            return false;
                        }
                    }
                }
                options.isFromIframe = isFromIframe;
            }
            const packageName = readOwnData(message, 'package');
            const plugin = readOwnData(message, 'plugin');
            const api = readOwnData(message, 'api');
            const invokeId = readOwnData(message, 'invokeId');
            const callback = readOwnData(message, 'callback');
            const error = readOwnData(message, 'error');
            // invoke() snapshots external payloads itself. Internal calls pass trusted data.
            const payload = this === IPC_MODULE
                ? readOwnData(message, 'payload')
                : snapshotValue(readOwnData(message, 'payload'), 0);
            const messagePayload = {
                __proto__: null,
                __ZM_INVOKE_KEY__: UTILS.isInIframe() ? undefined : __ZM_INVOKE_KEY__,
                package: packageName,
                plugin,
                api,
                invokeId,
                callback,
                error,
                options: { __proto__: null, ...options },
                payload
            };

            const frameId = MESSAGE_HANDLER.getFrameId();
            if (frameIPCMode === FRAME_IPC_MODE.DIRECT_OVER_PROXY) {
                messagePayload.options.frameId = frameId;
                messagePayload.options.randomFrameId = randomFrameId;
                messagePayload.options.internalFrameId = randomFrameId;
                messagePayload.options.subFrameUrl = window.location.href || document.URL;
            }
            else if (frameIPCMode === FRAME_IPC_MODE.PROXY)
            {
                messagePayload.options.frameId = frameId;
                messagePayload.options.internalFrameId = randomFrameId;
                messagePayload.options.subFrameUrl = window.location.href || document.URL;
            }
            
            const { data } = processIpcMessage(messagePayload);
                if (UTILS.isInIframe()) {
                    if (!isZoomDomain()) {
                        return false;
                    }
                    if (frameIPCMode === FRAME_IPC_MODE.PROXY || frameIPCMode === FRAME_IPC_MODE.DIRECT_OVER_PROXY) {
                       window.top.postMessage(data, '*');
                       return true;
                    } else {
                        console.error("frameIPCMode is error,value: ", frameIPCMode)
                        return false;
                    }
                } else {
                    if (!window.ipc || !window.ipc.postMessage) return false;
                    return window.ipc.postMessage(data, options);
                }
        }

        function handleDataRequestEvent(eventData) {
            if (!eventData.payload || !eventData.payload.replyId || eventData.payload.replyId.trim() === '') {
                return;
            }

            const purpose = eventData.payload && eventData.payload.payload && eventData.payload.payload.purpose;
            let responseData = null;

            switch (purpose) {
                case 'metrics':
                    responseData = window.__ZM_INTERNALS__.performance.getCurrentMetrics();
                    break;
                default:
                    break;
            }

            window.__ZM_INTERNALS__.invoke('unifywebview', 'event', 'reply', {
                replyId: eventData.payload.replyId,
                payload: responseData
            });
        }

        function registerDataRequestListener() {
            if (!isZoomDomain()) {
                return;
            }
            const handlerId = CALLBACK_MODULE.registerCallback((eventData) => {
                handleDataRequestEvent(eventData);
            }, false, 'event:listen:unifywebview:data-request');

            window.__ZM_INTERNALS__.invoke('unifywebview', 'event', 'listen', {
                event: 'data-request',
                package: 'unifywebview',
                handler: handlerId
            }).then((eventId) => {
                window.__ZM_INTERNALS__.registerEventListener('unifywebview', 'data-request', eventId, handlerId);
            }).catch((error) => {
                console.warn('Failed to listen to data-request event:', error);
            });
        }
       
        return {
            sendIpcMessage,
            checkConnection,
            setFrameIPCMode,
            registerDataRequestListener,
            isInWebView,
            isZoomDomain,
            getRandomFrameId: () => randomFrameId
        };
    })();

    const EVENT_MODULE = (function () {
        function initializeEventStorage() {
            if (!window.__zm_listeners__) {
                Object.defineProperty(window, '__zm_listeners__', {
                    value: Object.create(null)
                });
            }
        }

        function getPackageContainer(packageName) {
            if (!window.__zm_listeners__[packageName]) {
                Object.defineProperty(window.__zm_listeners__, packageName, {
                    value: Object.create(null),
                    configurable: true,
                    enumerable: true
                });
            }
            return window.__zm_listeners__[packageName];
        }

        function getEventContainer(packageContainer, eventName) {
            if (!packageContainer[eventName]) {
                Object.defineProperty(packageContainer, eventName, {
                    value: Object.create(null),
                    configurable: true,
                    enumerable: true
                });
            }
            return packageContainer[eventName];
        }

        function registerEventListener(packageName, eventName, eventId, handlerId) {
            initializeEventStorage();

            const packageContainer = getPackageContainer(packageName);
            const eventContainer = getEventContainer(packageContainer, eventName);

            const listener = {
                target: { kind: "Any" },
                handlerId: handlerId
            };

            Object.defineProperty(eventContainer, eventId, {
                value: listener,
                configurable: true,
                enumerable: true
            });
        }

        function unregisterListener(packageName, eventName, eventId) {
            if (!window.__zm_listeners__) return;

            const packageContainer = window.__zm_listeners__[packageName];
            if (!packageContainer) return;

            const eventContainer = packageContainer[eventName];
            if (!eventContainer) return;

            if (eventId === 0) {
                for (const id in eventContainer) {
                    if (eventContainer[id] && eventContainer[id].handlerId) {
                        CALLBACK_MODULE.unregisterCallback(eventContainer[id].handlerId);
                    }
                }
                delete packageContainer[eventName];

                if (Object.keys(packageContainer).length === 0) {
                    delete window.__zm_listeners__[packageName];
                }
            } else if (eventContainer[eventId]) {
                CALLBACK_MODULE.unregisterCallback(eventContainer[eventId].handlerId);
                delete eventContainer[eventId];

                if (Object.keys(eventContainer).length === 0) {
                    delete packageContainer[eventName];

                    if (Object.keys(packageContainer).length === 0) {
                        delete window.__zm_listeners__[packageName];
                    }
                }
            }
        }

        function handleIncomingEvent(eventData, ids) {
            if (!eventData.package || !window.__zm_listeners__) return;

            const packageContainer = window.__zm_listeners__[eventData.package];
            if (!packageContainer) return;

            const eventContainer = packageContainer[eventData.event];
            if (eventContainer) {
                for (const id of ids) {
                    const listener = eventContainer[id];
                    if (listener) {
                        eventData.id = id;
                        CALLBACK_MODULE.runCallback(listener.handlerId, eventData);
                    }
                }
            }

            const wildcardContainer = packageContainer['*'];
            if (wildcardContainer) {
                const propertyNames = Object.getOwnPropertyNames(wildcardContainer);
                for (const eventId of propertyNames) {
                    const listener = wildcardContainer[eventId];
                    if (listener && listener.handlerId) {
                        eventData.id = parseInt(eventId); // Convert to number if needed
                        CALLBACK_MODULE.runCallback(listener.handlerId, eventData);
                    }
                }
            }
        }

        return {
            registerEventListener,
            unregisterListener,
            handleIncomingEvent
        };
    })();

    function executeHandler(handler, data, invokeId, setResult) {
        const handleError = (error) => {
            setResult(invokeId, null, error && error.message ? error.message : String(error));
        };

        try {
            const result = handler(data);
            
            if (result && typeof result.then === 'function') {
                result.then((asyncResult) => {
                    setResult(invokeId, asyncResult, null);
                }).catch(handleError);
            } else {
                setResult(invokeId, result, null);
            }
        } catch (error) {
            handleError(error);
        }
    }

    const INVOKE_MODULE = (function () {
       
        class HybridError extends Error {
            constructor(code, message, invokeId) {
                super(code);
                this.code = code;
                this.message = message;
                this.invokeId = invokeId;
                if (typeof Error.captureStackTrace === "function") {
                    Error.captureStackTrace(this, HybridError);
                } else {
                    this.stack = (new Error(message)).stack;
                }
            }
        }

        const DEFAULT_TIMEOUT = 90 * 1000;

        async function invoke(packageName, plugin, api, payload = {}, options = {}) {
            if (this !== INVOKE_MODULE) {
                const snapshot = snapshotOptions(options);
                if (snapshot === null) {
                    throw new HybridError('NoPermission', 'options toJSON has been tampered with');
                }
                for (const key of RESERVED_OPTION_KEYS) {
                    if (Object.prototype.hasOwnProperty.call(snapshot, key)) {
                        throw new HybridError('NoPermission', `option "${key}" is reserved`);
                    }
                }
                options = snapshot;
                options.isFromIframe = isFromIframe;
                payload = snapshotValue(payload, 0);
            }
            if (UTILS.isInIframe()) {
                await MESSAGE_HANDLER.requestFrameId();
            }

            return new Promise((resolve, reject) => {
                const requestSize = JSON.stringify(payload).length;
                
                const callback = CALLBACK_MODULE.registerCallback((result) => {
                    clearTimeout(timeoutId);
                    
                    if (window.__ZM_INTERNALS__.debug) {
                        const responseSize = JSON.stringify(result).length;
                        window.__ZM_INTERNALS__.debug.storeApiCall({
                            package: packageName,
                            plugin: plugin,
                            api: api,
                            invokeId: invokeId,
                            requestSize: requestSize,
                            responseSize: responseSize,
                            code: 'NoError',
                            message: ''
                        });
                    }
                    
                    resolve(result);
                    CALLBACK_MODULE.unregisterCallback(error);
                }, true, `hybrid invoke resolve ${packageName}:${plugin}/${api}`);

                const error = CALLBACK_MODULE.registerCallback((err) => {
                    clearTimeout(timeoutId);
                    
                    if (window.__ZM_INTERNALS__.debug) {
                        const errorResponseSize = JSON.stringify(err).length;
                        window.__ZM_INTERNALS__.debug.storeApiCall({
                            package: packageName,
                            plugin: plugin,
                            api: api,
                            invokeId: invokeId,
                            requestSize: requestSize,
                            responseSize: errorResponseSize,
                            code: err.code,
                            message: err.message
                        });
                    }
                    
                    reject(new HybridError(err.code,err.message, invokeId));
                    CALLBACK_MODULE.unregisterCallback(callback);
                }, true, `hybrid invoke reject ${packageName}:${plugin}/${api}`);

                const now = new Date();
                const timestamp = now.getFullYear().toString() + '-' +
                    (now.getMonth() + 1).toString().padStart(2, '0') + '-' +
                    now.getDate().toString().padStart(2, '0') + '_' +
                    now.getHours().toString().padStart(2, '0') + ':' +
                    now.getMinutes().toString().padStart(2, '0') + ':' +
                    now.getSeconds().toString().padStart(2, '0') + '_' +
                    now.getMilliseconds().toString().padStart(3, '0');
                const randomNum = Math.floor(Math.random() * 10000000);
                const invokeId = `${packageName}:${plugin}/${api}_${timestamp}_${randomNum}`;
                
                const startTime = Date.now();
                if (window.__ZM_INTERNALS__.debug) {
                    window.__ZM_INTERNALS__.debug.storeApiCall({
                        package: packageName,
                        plugin: plugin,
                        api: api,
                        invokeId: invokeId,
                        requestSize: requestSize,
                        startTime: startTime
                    });
                }

                const timeout = (options.timeout && options.timeout * 1000 + 30000) || DEFAULT_TIMEOUT;
                const SLEEP_TOLERANCE = 30 * 1000;

                let timeoutId;
                let hasRetriedAfterSleep = false;
                const scheduleTimeout = () => {
                    const scheduledAt = Date.now();
                    timeoutId = setTimeout(() => {
                        const elapsed = Date.now() - scheduledAt;
                        if (elapsed > timeout + SLEEP_TOLERANCE && !hasRetriedAfterSleep) {
                            hasRetriedAfterSleep = true;
                            scheduleTimeout();
                            return;
                        }
                        window.__ZM_INTERNALS__.runCallback(error, { code: 'HybridError_JavascriptTimeout',message:''});
                    }, timeout);
                };
                scheduleTimeout();

                IPC_MODULE.sendIpcMessage({
                    package: packageName,
                    plugin,
                    api,
                    invokeId,
                    callback,
                    error,
                    payload,
                    options
                });
            });
        }


       
        const frontendHandlers = new Map();

        function registerFrontendHandler(params) {
            for (const [handlerId, handlerInfo] of frontendHandlers.entries()) {
                if (handlerInfo.package === params.package && 
                    handlerInfo.plugin === params.plugin && 
                    handlerInfo.api === params.api) {
                    return Promise.reject(new HybridError('RepeatedInvoke', 'API already registered'));
                }
            }
            
            const handlerId = window.__ZM_INTERNALS__.transformCallback(
                params.handler,
                false,
                `frontend registerInvoke ${params.package}:${params.plugin}/${params.api}`
            );
            
            return window.__ZM_INTERNALS__.invoke('unifywebview', 'api', 'registerInvoke', {
                params: {
                    package: params.package,
                    plugin: params.plugin,
                    api: params.api,
                    handlerId: handlerId
                }
            }).then((result) => {
                if (result) {
                    frontendHandlers.set(handlerId, {
                        handler: params.handler,
                        package: params.package,
                        plugin: params.plugin,
                        api: params.api
                    });
                }
                return result;
            });
        }

        function unregisterFrontendHandler(params) {
            return window.__ZM_INTERNALS__.invoke('unifywebview', 'api', 'unregisterInvoke', {
                params: {
                    package: params.package,
                    plugin: params.plugin,
                    api: params.api
                }
            }).then((result) => {
                if (result) {
                    for (const [handlerId, handlerInfo] of frontendHandlers.entries()) {
                        if (handlerInfo.package === params.package && 
                            handlerInfo.plugin === params.plugin && 
                            handlerInfo.api === params.api) {
                            frontendHandlers.delete(handlerId);
                            break;
                        }
                    }
                }
                return result;
            });
        }


        function executeFrontendHandler(handlerId, data, invokeId) {
            const handlerInfo = frontendHandlers.get(handlerId);
            if (!handlerInfo) {
                setInvokeResult(invokeId, null, 'Frontend handler not found');
                return;
            }


            if (handlerInfo.isFromIframe) {
                data.invokeId = invokeId;
                handlerInfo.handler(data);
                return;
            }
            
            executeHandler(handlerInfo.handler, data, invokeId, setInvokeResult);
        }

        function setInvokeResult(invokeId, result, error) {
            window.__ZM_INTERNALS__.invoke('unifywebview', 'api', 'frontendResponse', {
                params: {
                    invokeId: invokeId,
                    payload: result,
                    error: error || ''
                }
            });
        }

        return { 
            invoke,
            executeFrontendHandler,
            registerFrontendHandler,
            setInvokeResult,
            unregisterFrontendHandler,
            frontendHandlers
        };
    })();

    const MESSAGE_HANDLER = (function () {
        const DEFAULT_FRAME_ID = 'unregistered-frame';
        const frameRegistrations = new WeakMap();
        let frameId = null;
        let pendingReq = null;

        function setFrameInfo(iframeElement, registeredFrameId) {
            if (typeof HTMLIFrameElement === 'undefined' || !(iframeElement instanceof HTMLIFrameElement)
                || iframeElement.ownerDocument !== document || typeof registeredFrameId !== 'string'
                || !registeredFrameId.trim()) return false;

            frameRegistrations.set(iframeElement, registeredFrameId);
            return true;
        }

        function requestFrameId() {
            frameId = DEFAULT_FRAME_ID;
            return Promise.resolve(frameId);

            /*
            if (!UTILS.isInIframe()) return Promise.resolve(null);
            if (frameId) return Promise.resolve(frameId);
            if (pendingReq) return pendingReq.promise;

            const request = {};
            request.promise = new Promise((resolve) => {
                request.resolve = resolve;
                request.timer = setTimeout(() => {
                    if (pendingReq === request) {
                        resolveFrameIdRequest(DEFAULT_FRAME_ID);
                    }
                }, 10000);
            });
            pendingReq = request;

            try {
                window.parent.postMessage({ type: 'ZOOM_FRAME_REQUEST_ID', timestamp: Date.now() }, '*');
            } catch {
                resolveFrameIdRequest(DEFAULT_FRAME_ID);
            }
            return request.promise;
            */
        }

        function resolveFrameIdRequest(value) {
            if (frameId && frameId !== value) return;
            frameId = value;
            if (!pendingReq) return;
            clearTimeout(pendingReq.timer);
            pendingReq.resolve(frameId);
            pendingReq = null;
        }

        function cleanupIframeCallbacks(frameId) {
            if (!frameId) return;

            const handlerIds = new Set(
                CALLBACK_MODULE.getCallbacksInfo()
                    .filter(entry => entry.frameId === frameId)
                    .map(entry => entry.id)
            );
            if (handlerIds.size === 0) return;

            handlerIds.forEach(id => {
                CALLBACK_MODULE.unregisterCallback(id);
                INVOKE_MODULE.frontendHandlers.delete(id);
            });

            if (window.__zm_listeners__) {
                for (const pkg in window.__zm_listeners__) {
                    for (const eventName in window.__zm_listeners__[pkg]) {
                        const eventContainer = window.__zm_listeners__[pkg]?.[eventName];
                        if (!eventContainer) continue;
                        for (const eventId in eventContainer) {
                            const listener = eventContainer[eventId];
                            if (listener && handlerIds.has(listener.handlerId)) {
                                EVENT_MODULE.unregisterListener(pkg, eventName, parseInt(eventId));
                                window.__ZM_INTERNALS__?.invoke('unifywebview', 'event', 'unlisten', {
                                    package: pkg,
                                    event: eventName,
                                    eventId: parseInt(eventId)
                                }).catch(() => {});
                            }
                        }
                    }
                }
            }
        }

        function handleFrameIdRequest(event) {
            if (!event.source || !IPC_MODULE.isZoomDomain(event.origin)
                || event.data?.type !== 'ZOOM_FRAME_REQUEST_ID') return;

            try {
                if (event.source.parent !== window) return;

                let childFrameId = DEFAULT_FRAME_ID;
                try {
                    const iframe = Array.from(document.querySelectorAll('iframe'))
                        .find(element => element.contentWindow === event.source);
                    const registeredId = iframe && frameRegistrations.get(iframe);
                    if (registeredId && iframe.dataset.zoomFrameId === registeredId) {
                        childFrameId = registeredId;
                    }
                } catch {
                }
                event.source.postMessage({
                    type: 'ZOOM_FRAME_RESPONSE',
                    frameId: childFrameId
                }, event.origin);
            } catch {
            }
        }

        function handlerTopFrameMessage(event) {
            if (event.source !== window.parent && event.source !== window.top) return;
            if (event.isTrusted !== true) return;

            const messageData = event.data;
            if (messageData && messageData.type === 'ZOOM_FRAME_RESPONSE') {
                if (event.source !== window.parent || !IPC_MODULE.isZoomDomain(event.origin)) return;
                if (messageData.error) {
                    return resolveFrameIdRequest(DEFAULT_FRAME_ID);
                }
                if (typeof messageData.frameId !== 'string') return;

                const nextId = messageData.frameId.trim();
                if (!nextId || (frameId && frameId !== nextId)) return;

                resolveFrameIdRequest(nextId);
            }
            else if (messageData && messageData.type === '__zm_run_unifysdk_callback__') {
                const { callbackId, data } = messageData;
                CALLBACK_MODULE.runCallback(callbackId, data);
            }
            else if (messageData && messageData.type === '__zm_execute_frontend_handler__') {
                const handlerInfo = INVOKE_MODULE.frontendHandlers.get(messageData.handlerId);
                if (handlerInfo) {
                    executeHandler(handlerInfo.handler, messageData.data, messageData.data.invokeId, INVOKE_MODULE.setInvokeResult);
                } else {
                    INVOKE_MODULE.setInvokeResult(messageData.invokeId, null, 'Frontend handler not found');
                }
            }
        }


        function isDescendantFrame(source) {
            try {
                if (!source || source === window) return false;
                let current = source;
                for (let depth = 0; depth < 32; depth++) {
                    const parent = current.parent;
                    if (parent === window) return true;
                    if (!parent || parent === current) return false;
                    current = parent;
                }
            } catch (e) {
            }
            return false;
        }

        function handleChildMessage(event) {
            if (!event.data) return;
            if (event.isTrusted !== true) return;
            
            try {
                if (event.data.type === '__zm_frame_cleanup__') {
                    if (IPC_MODULE.isZoomDomain(event.origin)) {
                        cleanupIframeCallbacks(event.data.internalFrameId);
                    }
                    return;
                }
            } catch (error) {
            }
            
            if (!isDescendantFrame(event.source)) return;
            if (!event.source) return;

            try {
                let messageData = event.data;
                if (typeof messageData === 'string') {
                    messageData = JSON.parse(messageData);
                }

                if (!IPC_MODULE.isZoomDomain(event.origin) || !messageData.options || !messageData.options.subFrameUrl) {
                    return;
                }

                {
                    let originError = null;
                    try {
                        const subFrameOrigin = new URL(messageData.options.subFrameUrl).origin;
                        if (event.origin !== subFrameOrigin) {
                            originError = 'Origin mismatch';
                        }
                    } catch (e) {
                        originError = 'Invalid subFrameUrl';
                    }
                    if (originError) {
                        console.error('[UnifyWebView]', originError, '- event.origin:', event.origin, ', subFrameUrl:', messageData.options.subFrameUrl);
                        if (messageData.error && event.source) {
                            event.source.postMessage({
                                type: '__zm_run_unifysdk_callback__',
                                callbackId: messageData.error,
                                data: { code: 'NoPermission', message: originError }
                            }, '*');
                        }
                        return;
                    }
                }

                messageData.options.isFromIframe = true;
                const internalFrameId = messageData.options.internalFrameId ?? null;

                if (messageData.api === 'registerInvoke')
                {
                    const originalHandlerId = messageData.payload.params.handlerId;
                    const { package: packageName, plugin, api } = messageData.payload.params;
                    const newHandlerId = CALLBACK_MODULE.registerCallback((data) => {
                        event.source.postMessage({
                            type: '__zm_execute_frontend_handler__',
                            handlerId: originalHandlerId,
                            data: data
                        }, '*');
                    }, false, `iframe registerInvoke ${packageName}:${plugin}/${api}`, internalFrameId);
                    INVOKE_MODULE.frontendHandlers.set(newHandlerId, {
                        handler: (data) => CALLBACK_MODULE.runCallback(newHandlerId, data),
                        package: packageName,
                        plugin: plugin,
                        api: api,
                        isFromIframe: true
                    });
                    messageData.payload.params.handlerId = newHandlerId;
                }
                if (messageData && messageData.api && window.__ZM_INTERNALS__) {
                    INVOKE_MODULE.invoke(messageData.package, messageData.plugin,
                        messageData.api, messageData.payload, messageData.options, messageData.topFrameOrigin)
                        .then((result) => {
                            if (messageData.callback) {
                                if (messageData.api === 'listen') {
                                    const handlerId = CALLBACK_MODULE.registerCallback((eventData) => {
                                        event.source.postMessage({
                                            type: '__zm_run_unifysdk_callback__',
                                            callbackId: messageData.payload.handler,
                                            data: eventData
                                        }, '*');
                                    }, false, `iframe event:listen:${messageData.payload.package}:${messageData.payload.event}`, internalFrameId);
                                    EVENT_MODULE.registerEventListener(
                                        messageData.payload.package,
                                        messageData.payload.event,
                                        result,
                                        handlerId
                                    );
                                }
                                else if (messageData.api === 'unlisten') {
                                    EVENT_MODULE.unregisterListener(
                                        messageData.payload.package,
                                        messageData.payload.event,
                                        messageData.payload.eventId
                                    );
                                }
                                else if (messageData.api === 'unregisterInvoke') {
                                    const { package: packageName, plugin, api } = messageData.payload.params;
                                    for (const [handlerId, handlerInfo] of INVOKE_MODULE.frontendHandlers.entries()) {
                                        if (handlerInfo.package === packageName &&
                                            handlerInfo.plugin === plugin &&
                                            handlerInfo.api === api) {
                                            INVOKE_MODULE.frontendHandlers.delete(handlerId);
                                        }
                                    }
                                }

                                event.source.postMessage({
                                    type: '__zm_run_unifysdk_callback__',
                                    callbackId: messageData.callback,
                                    data: result
                                }, '*');
                            }
                        })
                        .catch((error) => {
                            if (messageData.error) {
                                event.source.postMessage({
                                    type: '__zm_run_unifysdk_callback__',
                                    callbackId: messageData.error,
                                    data: { code: error.code, message: error.message}
                                }, '*');
                            }
                        });
                }
            } catch (error) {
            }
        }

        function initializeMessageHandlers() {
            window.addEventListener('message', handleFrameIdRequest);
            if (UTILS.isInIframe()) {
                window.addEventListener('pagehide', (event) => {
                    if (event.persisted) return;
                    window.top?.postMessage({
                        type: '__zm_frame_cleanup__',
                        internalFrameId: IPC_MODULE.getRandomFrameId()
                    }, '*');
                });
                window.addEventListener('message', handlerTopFrameMessage);
            } else {
                window.addEventListener('message', handleChildMessage);
            }
        }

        return { initializeMessageHandlers, setFrameInfo, requestFrameId, getFrameId: () => frameId };
    })();

    const DEBUG_MODULE = (function () {
        let errorHistory = [];
        let apiCallHistory = new Map();
        let invokeTimeMap = new Map();
        
        function storeApiCall(apiCallInfo) {
            if (apiCallInfo.startTime) {
                invokeTimeMap.set(apiCallInfo.invokeId, apiCallInfo.startTime);
                return;
            }
            
            if (apiCallInfo.code && apiCallInfo.code != 'NoError') {
                errorHistory.push({
                    invokeId: apiCallInfo.invokeId,
                    code: apiCallInfo.code,
                    message: apiCallInfo.message
                });
            }
            
            const startTime = invokeTimeMap.get(apiCallInfo.invokeId);
            const endTime = Date.now();
            const duration = startTime ? endTime - startTime : 0;
            
            invokeTimeMap.delete(apiCallInfo.invokeId);
            
            const key = `${apiCallInfo.package}:${apiCallInfo.plugin}:${apiCallInfo.api}`;
            
            if (!apiCallHistory.has(key)) {
                apiCallHistory.set(key, {
                    stats: {
                        maxDuration: 0,
                        minDuration: 0,
                        avgDuration: 0,
                        callCount: 0,
                        failedCount: 0,
                        totalRequestSize: 0,
                        totalResponseSize: 0
                    }
                });
            }
            
            const apiData = apiCallHistory.get(key);
            const stats = apiData.stats;
            
            const requestSize = apiCallInfo.requestSize || 0;
            const responseSize = apiCallInfo.responseSize || 0;
            
            stats.callCount++;
            stats.totalRequestSize += requestSize;
            stats.totalResponseSize += responseSize;
            
            if (apiCallInfo.code && apiCallInfo.code != 'NoError') {
                stats.failedCount++;
            }
            
            if (stats.callCount === 1) {
                stats.maxDuration = duration;
                stats.minDuration = duration;
                stats.avgDuration = duration;
            } else {
                stats.maxDuration = Math.max(stats.maxDuration, duration);
                stats.minDuration = Math.min(stats.minDuration, duration);
                stats.avgDuration = Math.round(((stats.avgDuration * (stats.callCount - 1)) + duration) / stats.callCount * 100) / 100;
            }
        }

        function getErrorHistory() {
            return [...errorHistory];
        }

        function getApiCallHistory() {
            return new Map(apiCallHistory);
        }
        
        function clearErrorHistory() {
            errorHistory = [];
        }

        function clearApiCallHistory() {
            apiCallHistory.clear();
        }

        function clearAllHistory() {
            errorHistory = [];
            apiCallHistory.clear();
        }

        function getPendingApiCall() {
            return new Map(invokeTimeMap);
        }

        return {
            storeApiCall,
            getErrorHistory,
            clearErrorHistory,
            getApiCallHistory,
            clearApiCallHistory,
            clearAllHistory,
            getPendingApiCall
        };
    })();

    const PERFORMANCE_MODULE = (function () {
        const round = (n) => Math.round(n);
        const MAX_METRIC_DATA_SIZE = 1024;

        let metricsEnabled = true;
        let isInitialReportDone = false;
        let reportTimer = null;

        function reportMetrics() {
            if (!isInitialReportDone || !IPC_MODULE.isZoomDomain()) {
                return;
            }
            if (reportTimer) {
                clearTimeout(reportTimer);
            }
            reportTimer = setTimeout(() => {
                window.__ZM_INTERNALS__.invoke('unifywebview', 'api', 'reportMetrics', { params: JSON.stringify(getCurrentMetrics()) })
                    .catch((error) => {
                        console.error('[reportMetrics] failed:', error);
                    });
                reportTimer = null;
            }, 60000);
        }

        function createMetrics() {
            return {
                first_paint: null,
                first_contentful_paint: null,
                largest_contentful_paint: null,
                body_is_null: false,
                web_center_is_null: false,
                web_center_element_tree: null,
                long_tasks: [],
                total_block_time: 0,
                script_load_error: [],
                resource_error: [],
                resource_longtime: [],
                first_input: [],
                visibility_state: [],
                routes: [],
                navigation: null,
                unhandledrejection: [],
                js_error: [],
                memory: null
            };
        }

        let metrics = createMetrics();

        function clearMetrics() {
            if (reportTimer !== null) {
                clearTimeout(reportTimer);
                reportTimer = null;
            }
            metrics = createMetrics();
        }

        function setMetricsEnabled(enabled) {
            if (typeof enabled !== 'boolean') return;
            metricsEnabled = enabled;
            if (!enabled) clearMetrics();
        }

        function limitMetricData(value) {
            try {
                if (value === null || typeof value === 'number' || typeof value === 'boolean') return value;

                const data = removeSensitiveInfo(value);
                const text = typeof data === 'string' ? data : JSON.stringify(data);
                if (typeof text !== 'string') return null;
                return text.length > MAX_METRIC_DATA_SIZE ? text.slice(0, MAX_METRIC_DATA_SIZE) : text;
            } catch (error) {
                return null;
            }
        }

        function setMetricField(key, value) {
            if (!metricsEnabled) return;
            const data = limitMetricData(value);
            if (data === null) return;
            const oldValue = metrics[key];
            metrics[key] = data;
            if (oldValue !== data) {
                reportMetrics();
            }
        }

        function pushMetricField(key, payload) {
            if (!metricsEnabled) return;
            const data = limitMetricData(payload);
            if (data === null) return;
            if (!Array.isArray(metrics[key])) {
                metrics[key] = [];
            }
            metrics[key].push(data);
            if (metrics[key].length > 50) {
                metrics[key].shift();
            }
            reportMetrics();
        }

        function initHistoryHook()
        {
            const originalPushState = history.pushState;
            const originalReplaceState = history.replaceState;

            function handleRouteChange(type) {
                pushMetricField('routes', {
                    type,
                    url: location.href,
                    time: Date.now()
                });
            }

            history.pushState = function (...args) {
                originalPushState.apply(this, args);
                handleRouteChange('pushState');
            };

            history.replaceState = function (...args) {
                originalReplaceState.apply(this, args);
                handleRouteChange('replaceState');
            };

            window.addEventListener('popstate', () => handleRouteChange('popstate'));
        }

        function initializePerformanceObservers() {
            try {
                // Detect Mac/WebKit platform from unifyConfig
                const isMacWebKit = window.unifyConfig && 
                                    window.unifyConfig.systemParam && 
                                    window.unifyConfig.systemParam.deviceOs === 'mac' && 
                                    window.unifyConfig.systemParam.webviewName === 'WebKit';
                
                const ob = new PerformanceObserver((list) => {
                    for (const entry of list.getEntries()) {
                        if (entry.entryType === 'resource')
                        {
                            // Mac/WebKit doesn't provide responseStatus in Performance API
                            // Use alternative indicators for error detection
                            if (isMacWebKit) {
                                // Detect potential resource errors using available metrics on Mac
                                // Safe access to properties that may be undefined in older Safari versions
                                const transferSize = entry.transferSize || 0;
                                const encodedBodySize = entry.encodedBodySize || 0;
                                const nextHopProtocol = entry.nextHopProtocol || '';
                                
                                const isPotentialError = (
                                    // Response never completed
                                    entry.responseEnd === 0 ||
                                    // Zero duration with zero transfer size might indicate failure (except cached resources)
                                    (entry.duration === 0 && transferSize === 0 && entry.fetchStart === 0) ||
                                    // Cross-origin resource with no timing data (CORS issue or failure)
                                    (transferSize === 0 && 
                                     encodedBodySize === 0 && 
                                     entry.duration > 0 && 
                                     entry.responseStart === 0 &&
                                     entry.name.indexOf('.map') !== entry.name.length - 4) // Exclude source maps
                                );
                                
                                if (entry.duration > 500 && entry.name.indexOf('.js') === entry.name.length - 3)
                                {
                                    pushMetricField('resource_longtime', {
                                        url: entry.name, 
                                        duration: entry.duration, 
                                        load_start: entry.startTime, 
                                        transferSize: transferSize,
                                        time: Date.now()
                                    });
                                }
                            } else {
                                // Other platforms: use responseStatus if available
                                if (entry.duration > 100)
                                {
                                    pushMetricField('resource_longtime', {
                                        url: entry.name,
                                        duration: entry.duration,
                                        load_start: entry.startTime,
                                        responseStatus: entry.responseStatus,
                                        time: Date.now()
                                    });
                                }
                            }
                        }
                        else if (entry.entryType === 'paint')
                        {
                            if (entry.name === 'first-paint') {
                                setMetricField('first_paint', entry.startTime);
                            } else if (entry.name === 'first-contentful-paint') {
                                setMetricField('first_contentful_paint', entry.startTime);
                            }
                        }
                        else if (entry.entryType === 'event') {
                        }
                        else if (entry.entryType === 'longtask') {
                            pushMetricField('long_tasks', {
                                name: entry.name,
                                startTime: entry.startTime,
                                duration: entry.duration,
                                time: Date.now()
                            });
                        }
                        else if (entry.entryType === 'navigation') {
                            setMetricField('navigation', {
                                url: entry.name,
                                duration: entry.duration,
                                activationStart: entry.activationStart,
                                connectStart: entry.connectStart,
                                connectEnd: entry.connectEnd,
                                decodedBodySize: entry.decodedBodySize,
                                encodedBodySize: entry.encodedBodySize,
                                firstInterimResponseStart: entry.firstInterimResponseStart,
                                finalResponseHeadersStart: entry.finalResponseHeadersStart,
                                redirectCount: entry.redirectCount,
                                redirectStart: entry.redirectStart,
                                redirectEnd: entry.redirectEnd,
                                requestStart: entry.requestStart,
                                responseStart: entry.responseStart,
                                responseEnd: entry.responseEnd,
                                responseStatus: entry.responseStatus,
                                unloadEventEnd: entry.unloadEventEnd,
                                unloadEventStart: entry.unloadEventStart,
                                initiatorType: entry.initiatorType,
                                domContentLoadedEventStart: entry.domContentLoadedEventStart,
                                domComplete: entry.domComplete,
                                domainLookupStart: entry.domainLookupStart,
                                domainLookupEnd: entry.domainLookupEnd,
                                loadEventStart: entry.loadEventStart,
                                loadEventEnd: entry.loadEventEnd,
                                fetchStart: entry.fetchStart
                            });
                        }
                        else if (entry.entryType === 'first-input') {
                            setMetricField('first_input', {
                                name: entry.name,
                                startTime: entry.startTime,
                                time: Date.now()
                            });
                        }
                        else if (entry.entryType === 'largest-contentful-paint') {
                            setMetricField('largest_contentful_paint', entry.startTime);
                        }
                        else if (entry.entryType === 'visibility-state') {
                            pushMetricField('visibility_state', {
                                name: entry.name,
                                startTime: entry.startTime,
                                time: Date.now()
                            });
                        }
                    }
                });
               
                ob.observe({
                    entryTypes: ['resource', 'longtask', 'paint', 'navigation', 'first-input', 'largest-contentful-paint', 'visibility-state', 'event']
                });
            } catch (e) {
               
            }

            window.addEventListener('unhandledrejection', (event) => {
                pushMetricField('unhandledrejection', {
                    reason: event.reason
                });
            });

            window.addEventListener('error', (event) => {
                if (event.target && event.target !== window)
                {
                    if (event.target.tagName === 'SCRIPT') {
                        pushMetricField('script_load_error', { url: event.target.src, time: Date.now() })
                    }
                }
                else {
                    pushMetricField('js_error', {
                        message: event.message,
                        filename: event.filename,
                        lineno: event.lineno,
                        colno: event.colno,
                        error: event.error 
                    });
                }
            }, true); 
        }

        /**
        * Get current performance metrics
        */
        function getElementInfo() {
            if (document.body.children.length === 0) {
                setMetricField('body_is_null', true);
            }
            else {
                const screenWidth = window.innerWidth;
                const screenHeight = window.innerHeight;

                const rows = 5;
                const cols = 5;
                const samplePoints = [];
                for (let i = 0; i < rows; i++) {
                    for (let j = 0; j < cols; j++) {
                        const x = ((j + 0.5) / cols) * screenWidth;
                        const y = ((i + 0.5) / rows) * screenHeight;
                        samplePoints.push({ x, y });
                    }
                }

                let maxDepth = 0;
                for (const point of samplePoints) {
                    const elements = document.elementsFromPoint(point.x, point.y);

                    if (elements.length > maxDepth) {
                        setMetricField('web_center_element_tree', elements.map(e => e.tagName).join('<'));
                        maxDepth = elements.length;
                    }
                }

                if (maxDepth <= 2) {
                    setMetricField('web_center_is_null', true);
                }
            }
        }

        function startPerformanceMonitoring() {
            initHistoryHook()
            initializePerformanceObservers();

            window.addEventListener('load', () => {
                if (!IPC_MODULE.isZoomDomain()) return;
                setTimeout(() => {
                    getElementInfo()
                    window.__ZM_INTERNALS__.invoke('unifywebview', 'api', 'reportMetrics', { params: JSON.stringify(getCurrentMetrics()) })
                        .then(() => {
                            isInitialReportDone = true;
                        })
                        .catch((error) => {
                            console.error('[reportMetrics] failed:', error);
                            isInitialReportDone = true;
                        });
                }, 5000);
            });
        }

        const SENSITIVE_PARAM_RE = /([?&])(jwt|access_token|token|tokenType|deviceId|requestToken|secret|password|access_key|api_key|authorization)=([^&]*)/gi;

        const SENSITIVE_KEYS = [
            'authorization', 'cookie', 'set-cookie',
            'x-zm-token', 'x-csrf-token', 'x-xsrf-token',
            'token', 'access_token', 'jwt', 'password', 'secret',
            'api_key', 'access_key', 'requesttoken'
        ];

        function redactUrl(url) {
            if (typeof url !== 'string') return url;
            return url.replace(SENSITIVE_PARAM_RE, function (_, prefix, key, _value) {
                return prefix + key + '=[REDACTED]';
            });
        }

        function isSensitiveKey(key) {
            var lower = key.toLowerCase();
            for (var i = 0; i < SENSITIVE_KEYS.length; i++) {
                if (lower === SENSITIVE_KEYS[i]) return true;
            }
            return false;
        }

        var MAX_REDACT_DEPTH = 20;

        function removeSensitiveInfo(value, parentKey, _seen, _depth) {
            try {
                if (value == null) return value;
                if (parentKey && isSensitiveKey(parentKey)) return '[REDACTED]';
                if (typeof value === 'string') return redactUrl(value);
                if (typeof value === 'object') {
                    if (_depth == null) _depth = 0;
                    if (_depth >= MAX_REDACT_DEPTH) return '[MaxDepth]';
                    if (!_seen) _seen = new WeakSet();
                    if (_seen.has(value)) return '[Circular]';
                    _seen.add(value);
                    if (Array.isArray(value)) return value.map(function (item) { return removeSensitiveInfo(item, undefined, _seen, _depth + 1); });
                    var result = {};
                    for (var k in value) {
                        if (Object.prototype.hasOwnProperty.call(value, k)) {
                            result[k] = removeSensitiveInfo(value[k], k, _seen, _depth + 1);
                        }
                    }
                    return result;
                }
                return value;
            } catch (error) {
                return null;
            }
        }

        function getCurrentMetrics() {
            setMetricField('url', location.href);
            setMetricField('visibilityState', document.visibilityState);
            if (performance && performance.memory) {
                metrics.memory = {
                    usedJSHeapSize: Math.round(performance.memory.usedJSHeapSize / (1024 * 1024)),
                    totalJSHeapSize: Math.round(performance.memory.totalJSHeapSize / (1024 * 1024)),
                    jsHeapSizeLimit: Math.round(performance.memory.jsHeapSizeLimit / (1024 * 1024))
                };
            }
            return metrics;
        }

        function setResourceLoadMetrics(resourceLoadMetrics) {
            if (!resourceLoadMetrics || !Array.isArray(resourceLoadMetrics.resource_error)) {
                setMetricField('resource_error', []);
                return;
            }

            setMetricField('resource_error', resourceLoadMetrics.resource_error);
        }

        return {
            startPerformanceMonitoring,
            getCurrentMetrics,
            setResourceLoadMetrics,
            clearMetrics,
            setMetricsEnabled
        };
    })();


    Object.defineProperty(window.__ZM_INTERNALS__, 'ipc', {
        value: IPC_MODULE.sendIpcMessage
    });

    Object.defineProperty(window.__ZM_INTERNALS__, 'setFrameIPCMode', {
        value: IPC_MODULE.setFrameIPCMode
    });

    Object.defineProperty(window.__ZM_INTERNALS__, 'isInWebView', {
        value: IPC_MODULE.isInWebView
    });

    Object.defineProperty(window.__ZM_INTERNALS__, 'transformCallback', {
        value: CALLBACK_MODULE.registerCallback
    });

    Object.defineProperty(window.__ZM_INTERNALS__, 'unregisterCallback', {
        value: CALLBACK_MODULE.unregisterCallback
    });

    Object.defineProperty(window.__ZM_INTERNALS__, 'runCallback', {
        value: CALLBACK_MODULE.runCallback
    });

    Object.defineProperty(window.__ZM_INTERNALS__, 'getCallbacksInfo', {
        value: CALLBACK_MODULE.getCallbacksInfo
    });

    Object.defineProperty(window.__ZM_INTERNALS__, 'registerEventListener', {
        value: EVENT_MODULE.registerEventListener
    });

    Object.defineProperty(window.__ZM_INTERNALS__, 'unregisterListener', {
        value: EVENT_MODULE.unregisterListener
    });

    Object.defineProperty(window.__ZM_INTERNALS__, 'invoke', {
        value: INVOKE_MODULE.invoke
    });

    Object.defineProperty(window.__ZM_INTERNALS__, 'setFrameInfo', {
        value: MESSAGE_HANDLER.setFrameInfo
    });

    Object.defineProperty(window, '__zm_listeners_id__', {
        value: EVENT_MODULE.handleIncomingEvent
    });

    Object.defineProperty(window.__ZM_INTERNALS__, 'performance', {
        value: PERFORMANCE_MODULE
    });

    Object.defineProperty(window.__ZM_INTERNALS__, 'debug', {
        value: DEBUG_MODULE
    });

    Object.defineProperty(window.__ZM_INTERNALS__, 'executeFrontendHandler', {
        value: INVOKE_MODULE.executeFrontendHandler
    });

    Object.defineProperty(window.__ZM_INTERNALS__, 'registerFrontendHandler', {
        value: INVOKE_MODULE.registerFrontendHandler
    });

    Object.defineProperty(window.__ZM_INTERNALS__, 'unregisterFrontendHandler', {
        value: INVOKE_MODULE.unregisterFrontendHandler
    });

   
    MESSAGE_HANDLER.initializeMessageHandlers();
    if (PERFORMANCE_ENABLED) {
        PERFORMANCE_MODULE.startPerformanceMonitoring();
    }

    window.addEventListener('DOMContentLoaded', () => {
        if (!UTILS.isInIframe()) {
            IPC_MODULE.registerDataRequestListener();
            IPC_MODULE.checkConnection();
        }
    });

   

})(); // End of main IIFE

} catch (error) {
    console.error('preload js execution failed:', error);
}
