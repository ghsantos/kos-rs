# kos-craby

React Native TurboModule (Craby) exposing the KleverOS Rust wallet SDK (`kos`) to React Native. It re-uses the public API from `kos-mobile` so existing JS consumers can migrate with minimal changes.

The package is split into three native modules:

- `KosCraby` — wallet/transaction generation, signing, encryption, and chain queries.
- `KosNumbers` — arbitrary-precision decimal arithmetic (`BigNumber`).
- `KosSigner` — xpub derivation, ECDSA signing, HMAC-SHA256, and ECIES encrypt/decrypt.

## Requirements

- React Native >= 0.76 with the New Architecture enabled.
- Rust toolchain managed by `packages/kos-craby/rust-toolchain.toml`.
- `protoc` (for `kos-codec` protobuf generation).
- Android SDK + NDK, or Xcode for iOS.
- `crabygen` CLI.

## Package layout

```
packages/kos-craby/
├── src/NativeKosCraby.ts       # Wallet/transaction spec
├── src/NativeKosNumbers.ts     # BigNumber spec
├── src/NativeKosSigner.ts      # Signer spec
├── crates/lib/                 # Rust implementation
│   ├── src/kos_craby_impl.rs   # KosCraby methods
│   ├── src/kos_numbers_impl.rs # KosNumbers methods
│   ├── src/kos_signer_impl.rs  # KosSigner methods
│   └── src/convert.rs          # Bridging type conversions
├── android/                    # Generated Android artifacts
├── ios/                        # Generated iOS xcframework
├── cpp/                        # Generated C++ stubs
└── dist/                       # Compiled JS/TS declarations
```

## Build

1. Make sure the `tron` protobuf submodule is initialized:
   ```bash
   git submodule update --init --recursive
   ```
2. Install JS dependencies:
   ```bash
   npm install
   ```
3. Regenerate the Rust/C++ bindings from the TypeScript specs:
   ```bash
   npx crabygen
   ```
4. Build native Android + iOS artifacts and the JS bundle:
   ```bash
   npm run build
   ```

`crabygen build` uses `ANDROID_NDK_HOME` (or `ANDROID_HOME/ndk`) to locate the Android NDK. On macOS with a standard Android SDK install this is usually:

```bash
export ANDROID_NDK_HOME=$HOME/Library/Android/sdk/ndk/<version>
```

Some systems also need the NDK linker exposed to Cargo:

```bash
export CARGO_TARGET_AARCH64_LINUX_ANDROID_LINKER=$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/darwin-x86_64/bin/aarch64-linux-android23-clang
export CARGO_TARGET_ARMV7_LINUX_ANDROIDEABI_LINKER=$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/darwin-x86_64/bin/armv7a-linux-androideabi23-clang
export CARGO_TARGET_X86_64_LINUX_ANDROID_LINKER=$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/darwin-x86_64/bin/x86_64-linux-android23-clang
export CARGO_TARGET_I686_LINUX_ANDROID_LINKER=$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/darwin-x86_64/bin/i686-linux-android23-clang
```

## Example app

A runnable React Native example is in `packages/kos-craby/example`:

```bash
cd packages/kos-craby/example
npm install

# iOS (CocoaPods + New Architecture)
cd ios
bundle install # only once
bundle exec pod install
cd ..
npx react-native run-ios

# Android (New Architecture is enabled in gradle.properties)
npx react-native run-android
```

The app has buttons to exercise `KosCraby`, `KosNumbers`, and `KosSigner` and logs the results.

## Verification

- Rust compile/test: `cargo test --lib` (from `packages/kos-craby`)
- TypeScript typecheck: `npm run typecheck`
- Native build: `npm run build`
- Example app render test: `cd example && npm test`

## Known issues / notes

- `kos-codec` requires the `tron` protobuf submodule. If `protoc` complains about missing `src/protos/tron/...` files, re-run `git submodule update --init --recursive`.
- `crabygen build` does not set the Cargo target linker environment variables itself. If Android linking fails with `ld: unknown options`, set the `CARGO_TARGET_*_LINKER` variables shown above before building.
- `kos` errors (`ChainError`) do not implement `std::error::Error`, so the module converts them to `anyhow::Error` via their `Display` string.
- `BigNumber` is exposed with `digits`, `scale`, and `sign` fields to match the internal `bigdecimal`/`num-bigint` representation.

## Publishing

1. Run `npm run build` to generate `dist/`, `android/`, and `ios/` artifacts.
2. Bump `version` in `package.json` and `Cargo.toml` if the Rust code changed.
3. Publish with `npm publish`.
