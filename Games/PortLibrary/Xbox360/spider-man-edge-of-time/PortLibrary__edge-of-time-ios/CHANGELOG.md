# Changelog

## 0.1.0 — Fix 3 Mobile (build 5)

- ARM64 ordering: restore 86 guest memory barriers.
- Shader cache: 14,398 entries; 2,090 indexed blocks in the local build.
- Mobile memory: decompress 256 KiB blocks on demand; precompute canonical shader identifiers.
- Graphics: synchronous rendering baseline; two pipeline workers.
- Disable runtime missing-shader capture for normal test build.
- Minimum OS remains iOS/iPadOS 18.0.
- Build/packaging validated; developer reports smooth operation. Full campaign and device matrix remain unverified.
