# Meeting SDK for macOS: FIPS configuration

FIPS is disabled by default (`enableFips = NO`).

If your app does not enable FIPS, no additional FIPS setup is required; you can
skip the configuration steps below.

The following configuration is required only when enabling FIPS.

## Required files

To enable FIPS, include both files in the app:

```text
MyApp.app/Contents/Frameworks/fips.dylib
MyApp.app/Contents/Resources/fipsmodule.cnf
```

The cnf must match the final signed `fips.dylib`. If re-signing changes this file,
the old cnf will not enable FIPS. Including these files does not itself enable FIPS.

The SDK includes `update_fips_cnf.sh` and a matching `openssl` toolchain. Keep them
together outside your app. Do not modify or re-sign the supplied OpenSSL binaries.
The script selects a compatible architecture automatically.
An Intel-only `fips.dylib` needs an Intel toolchain (Rosetta on Apple silicon).

## Enable FIPS

Set `enableFips = YES` before initializing the SDK:

```objc
// Configure before calling initSDKWithParams:.
ZoomSDKInitParams *initParams = [[ZoomSDKInitParams alloc] init];
initParams.enableFips = YES;
```

Set your other initialization options as usual. The samples keep FIPS disabled
until you set this parameter. Changing the selection after SDK cleanup requires
restarting the process.

When enabling FIPS with a Release SDK, the host app and `fips.dylib` must have
valid Apple-issued signatures from the same team. Xcode's ad-hoc "Sign to Run
Locally" does not meet this requirement; use an Apple signing certificate.

Choose one workflow. The supplied sample uses Option 1.

## Option 1: Automate Xcode Build & Run

The sample generates `fipsmodule.cnf` during each build, after signing
`fips.dylib` and before Xcode signs the app. No extra app-signing command is
needed for that build. Do not add the supplied cnf to the sample project or
**Copy Bundle Resources**; the cnf in the SDK folder is for manual integration.

The sample already includes the following phase. To add it to your own project:

1. Keep `fips.dylib` in Copy Files / Embed Frameworks with **Code Sign On Copy**.
2. Do not copy `fipsmodule.cnf` through **Copy Bundle Resources** or a Copy Files
   phase. This script generates it directly in the app's Resources folder.
3. Add a **Run Script** phase after the phase that copies and signs `fips.dylib`. Use:

```sh
set -eu
# Locate the FIPS tools using the supplied sample's directory layout.
FIPS_SDK_ROOT="${SRCROOT}/../ZoomSDK"

# Generate cnf for the signed fips.dylib inside the app. Xcode signs the app afterward.
/bin/sh "${FIPS_SDK_ROOT}/update_fips_cnf.sh" \
  --app "${TARGET_BUILD_DIR}/${WRAPPER_NAME}" \
  --build-phase --work-dir "${TARGET_TEMP_DIR}/FIPSUpdate"
```

4. Configure the phase's **Input Files** (supplied sample paths):

```text
$(TARGET_BUILD_DIR)/$(FRAMEWORKS_FOLDER_PATH)/fips.dylib
$(SRCROOT)/../ZoomSDK/update_fips_cnf.sh
$(SRCROOT)/../ZoomSDK/openssl/bin/openssl
$(SRCROOT)/../ZoomSDK/openssl/bin/libssl.3.dylib
$(SRCROOT)/../ZoomSDK/openssl/bin/libcrypto.3.dylib
```

For your own project, set these paths and `FIPS_SDK_ROOT` to the actual FIPS tools
folder.

5. Configure **Output Files**, including scratch space for script sandbox access:

```text
$(TARGET_BUILD_DIR)/$(UNLOCALIZED_RESOURCES_FOLDER_PATH)/fipsmodule.cnf
$(TARGET_TEMP_DIR)/FIPSUpdate
```

6. Uncheck **Based on dependency analysis** so the cnf is refreshed on every build.

Build-phase mode updates only the current Xcode product and does not sign it.
If exporting an archive changes the signature of `fips.dylib` inside the app,
update the exported app using Option 2.

## Option 2: Update after building or exporting

For manual integration, add the supplied `fipsmodule.cnf` to **Copy Bundle
Resources** without the FIPS Run Script from Option 1. To switch the sample to
this workflow, remove its **Update FIPS cnf** phase first.

Finish signing the app and its embedded libraries first. The app and `fips.dylib`
must use Apple-issued certificates from the same team. Run the following from
the folder containing this guide and `update_fips_cnf.sh`; replace the example
app path below.

Set `--identity` to the 40-character SHA1 fingerprint of the certificate you used
to sign your app. Find that certificate by name in step 1 and copy the SHA1 from
the same line.

```sh
# 1. Find the certificate used to sign your app and copy its SHA1.
/usr/bin/security find-identity -v -p codesigning

# 2. Create MyApp-FIPS.app, update its cnf, and automatically re-sign the outer app.
# The original app and fips.dylib are not modified.
/bin/sh ./update_fips_cnf.sh \
  --app "/path/to/MyApp.app" \
  --identity "YOUR_APP_SIGNING_CERTIFICATE_SHA1"

# 3. Optional: verify the output cnf against the app's fips.dylib, without changes.
/bin/sh ./update_fips_cnf.sh --app "/path/to/MyApp-FIPS.app" --verify-only
```

The script signs only the outer app, without `--deep`; no additional signing
command is needed. Use `--output "/path/to/NewName.app"` to choose another output.
Existing outputs are never overwritten.

The script preserves existing app signing metadata and entitlements; it does not
convert provisioning profiles or development entitlements for another distribution
channel. Finish that conversion/export before running the tool.
If a later export changes the signature of `fips.dylib`, run the tool on the
exported app again.
Perform notarization after this step; the tool does not submit or notarize apps.

## Xcode debugging workaround (current version)

On Apple silicon, LLDB may stop at an illegal instruction while the FIPS module
probes CPU features. In Xcode, navigate to **Product → Scheme → Edit Scheme → Run
→ Arguments** and add the following environment variable:

```text
OPENSSL_armcap=0
```

Use **Name** `OPENSSL_armcap` and **Value** `0`, then relaunch the app. The supplied
sample Run schemes already include this setting.

This debugging-only workaround skips ARM CPU feature probing and disables ARM
hardware acceleration for OpenSSL. It does not replace the matching cnf or valid
signatures. Do not use it for production launches or performance measurements;
the sample Profile schemes do not inherit it.
