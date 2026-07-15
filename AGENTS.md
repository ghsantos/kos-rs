# Agent Notes for kos-rs / kos-nitro

## Project Structure

- `packages/kos-nitro/` - Rust FFI crate exposing `extern "C"` functions
- `packages/react-native-kos-nitro/packages/react-native-kos-nitro/` - Nitro module (C++ HybridObject + TS spec)
- `packages/react-native-kos-nitro/example/` - React Native example app (created with RN CLI)

## Build Commands

### Rust Tests
```bash
cargo test -p kos-nitro
```

### iOS Libraries
```bash
cd packages/kos-nitro
bash build_ios.sh
```

Requires Rust targets: `x86_64-apple-ios`, `aarch64-apple-ios-sim`, `aarch64-apple-ios`.

Produces: `packages/react-native-kos-nitro/packages/react-native-kos-nitro/ios/KosNitro.xcframework`

### Android Libraries
```bash
export ANDROID_NDK_HOME=/path/to/android-ndk
bash packages/kos-nitro/build_android.sh
```

Produces `.a` files in `packages/react-native-kos-nitro/packages/react-native-kos-nitro/android/src/main/jniLibs/`

### Nitro Module Build
```bash
cd packages/react-native-kos-nitro/packages/react-native-kos-nitro
npm install
npm run build
```

### Example App Setup
```bash
cd packages/react-native-kos-nitro/example
npm install

# iOS
cd ios && pod install

# Android
# Requires ANDROID_HOME and NDK
```

### Example App Tests
```bash
cd packages/react-native-kos-nitro/example
npx jest
```

## Environment Requirements

- Rust toolchain (install via rustup)
- Node.js 22+
- For Android: Android SDK + NDK r27b
- For iOS: macOS + Xcode 16.4

## Key Design Decisions

- JSON strings over the Rust/C++ FFI boundary for complex objects (avoids hand-maintaining C structs)
- C++ implementation on both iOS and Android (shared Rust bridge)
- `crate-type = ["staticlib", "cdylib", "rlib"]` in `kos-nitro/Cargo.toml`
- iOS xcframework: both slices must use the same binary name (`libkos_nitro.a`)

## Known Issues / Blockers

- Android prebuilt libraries require `ANDROID_NDK_HOME` set and NDK installed
- The example app uses `npm` (not `bun`) for dependency management
- CI workflows were updated from `bun` to `npm` and now reference the `example/` directory correctly
