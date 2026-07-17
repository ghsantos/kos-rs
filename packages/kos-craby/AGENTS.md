# Agent Notes: kos-craby

## Verified build/test commands

```bash
cd packages/kos-craby

# Native Rust logic
cargo test --lib

# Generate Rust/C++ bindings from TS specs
npx crabygen

# TypeScript checks
npm run typecheck

# Native Android + iOS artifacts + JS bundle
npm run build

# Example app (separate npm project)
cd example
npm install
npx tsc --noEmit
npm test
```

## Important setup

- Initialize the `tron` protobuf submodule before first build:
  ```bash
  git submodule update --init --recursive
  ```
- `kos-codec/build.rs` will fail if the `packages/kos-codec/src/protos/tron` submodule is missing.

## Android NDK linker workaround

`crabygen build` does not set Cargo linker env vars for Android. If you see `ld: unknown options` during the Android build, export the target linkers before running `npm run build`:

```bash
export ANDROID_NDK_HOME=$HOME/Library/Android/sdk/ndk/<version>
export CARGO_TARGET_AARCH64_LINUX_ANDROID_LINKER=$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/darwin-x86_64/bin/aarch64-linux-android23-clang
export CARGO_TARGET_ARMV7_LINUX_ANDROIDEABI_LINKER=$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/darwin-x86_64/bin/armv7a-linux-androideabi23-clang
export CARGO_TARGET_X86_64_LINUX_ANDROID_LINKER=$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/darwin-x86_64/bin/x86_64-linux-android23-clang
export CARGO_TARGET_I686_LINUX_ANDROID_LINKER=$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/darwin-x86_64/bin/i686-linux-android23-clang
```

## Code conventions

- Specs live in `src/Native*.ts` and are processed by `crabygen`.
- Do not edit `crates/lib/src/generated.rs`, `crates/lib/src/ffi.rs`, or files under `cpp/`, `android/`, `ios/`; they are generated.
- Implementation files are `crates/lib/src/kos_craby_impl.rs`, `kos_numbers_impl.rs`, and `kos_signer_impl.rs`.
- Shared conversion helpers are in `crates/lib/src/convert.rs`.
- `Promise<T>` in Rust is `Result<T, anyhow::Error>` from `craby::prelude`.
- `kos` `ChainError` does not implement `std::error::Error`; convert to `anyhow::Error` with `anyhow!(e.to_string())`.
- `lwk_*` and `ecies` crates are used only by `KosSigner`; `bigdecimal`/`num-bigint`/`num-traits` only by `KosNumbers`.
- The `example` app depends on `kos-craby` via `file:..` and has its own `node_modules`; run `npm install` inside `example` before building/running.
