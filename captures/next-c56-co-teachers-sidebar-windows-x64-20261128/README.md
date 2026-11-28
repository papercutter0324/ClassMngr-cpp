# C56 co-teachers sidebar visual evidence

Four context-labeled offscreen screenshots of the Next dynamic co-teachers sidebar, captured by the focused Windows x64 Debug CTest runs.

## Captures

| File | Locale | Theme | Dimensions |
| --- | --- | --- | --- |
| next-co-teachers-sidebar-english-light.png | en_US | Light | 1024 × 720 |
| next-co-teachers-sidebar-english-dark.png | en_US | Dark | 1024 × 720 |
| next-co-teachers-sidebar-korean-light.png | ko_KR | Light | 1024 × 720 |
| next-co-teachers-sidebar-korean-dark.png | ko_KR | Dark | 1024 × 720 |

All four images were reviewed. The two pre-existing output images, english-light.png and korean-dark.png, retained their original SHA-256 values after the selected CTests.

## Build and verification

Build target: ClassMngrNextBootstrapTests in build/windows-x64-debug, Debug configuration, Visual Studio 18 2026 generator, CMake 4.4.2, MSBuild 18.12.3. The host reported Microsoft Windows NT 10.0.26300.0 and AMD64.

The exact focused CTest command and full output are preserved in ctest.log. It ran six tests: #222, #223, and #228–#231. Result: 6 passed, 0 failed. Generated Qt resources required reviewed access for execution.

manifest.json records each screenshot's test, dimensions, byte count, SHA-256, host/build provenance, and scope limits. SHA256SUMS lists hashes for every package file except itself.

## Scope and limits

This package documents the Next dynamic sidebar, not the C28 detail view. It is offscreen visual evidence only: it makes no pixel-parity claim and no native-window capture claim.
