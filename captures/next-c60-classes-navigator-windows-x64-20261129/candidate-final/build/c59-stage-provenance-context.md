# P10-C59-WIN64-CANDIDATE — curated final evidence

This compact package contains 39 accepted evidence files copied from retry-r5, plus this README, package-index.json, and SHA256SUMS.txt (42 files total). The index maps every copied file to its retry-r5 relative path, byte length, and SHA-256. The checksum file covers every package file except itself exactly once.

## Four-context popup captures

| Context | Native popup size | PNG SHA-256 | Image |
| --- | ---: | --- | --- |
| en_US light | 309 x 236 | 8653448013492f9e71586c5841042e99f52e3a014812a9bbf0c38739f92826cb | [PNG](screenshots/next-schedule-preferences-en_US-light.png) |
| en_US dark | 309 x 251 | bee197d6d3189f116a1aae12faf891cdf2a80aef06fd8548d4f7cab149702707 | [PNG](screenshots/next-schedule-preferences-en_US-dark.png) |
| ko_KR light | 275 x 245 | f9a1599580041fedf906d18800d9b7a3d9fd0292982c59e00616cf7be8fda007 | [PNG](screenshots/next-schedule-preferences-ko_KR-light.png) |
| ko_KR dark | 275 x 260 | 98d8005189758221cc9fe48df6cde15222acfe6061fa3fe468f5692f7ee00eba | [PNG](screenshots/next-schedule-preferences-ko_KR-dark.png) |

All five preference rows and both menu actions were visible and readable in each capture. Checked: English teacher names, Show weekends, and Show all intensive hours. Unchecked: 24-hour time and Testing affects M1. Checkbox AutomationIds and UIA toggle states were unavailable; visible state was reviewed from the captured native QMenu pixels. CTest #619 independently covers behavior and persistence.

## Build, resource, and test evidence

The included build-evidence files contain the accepted current-source build, resource install/audit, inventory check, and focused CTest evidence. Those inventory, build, install, audit, and CTest logs originated in retry-r2 and were copied byte-identically into retry-r5; this bundle includes the retry-r5 copies. The build completed at revision 2c26ea32df6125a786955353d85fdf59c4407396; CTests #604, #618, and #619 passed 3/3 in 14.01 seconds. See [build results](build-evidence/build-results.json), [build log](build-evidence/logs/build-current-targets.log), [resource audit log](build-evidence/logs/audit-current-resource-stage.log), and [focused CTest log](build-evidence/logs/ctest-current-604-618-619.log). The full suite was not run.

Retry-r4 supplied the resource stage used by retry-r5. The retry-r2, retry-r4, and retry-r5 stage directories were compared: 199 files, matching relative paths and SHA-256 hashes. This bundle contains the accepted retry-r5 evidence and the eight local build-evidence copies; it does not bundle a retry-r2 directory or a runtime stage.

## Isolation and limitations

Per-context settings INIs, child-environment verification, process-completion records, UI action logs, and visible-window inventories are included under runtime/; see the [package index](package-index.json). The disposable .tps workspace clones are not included. Their recorded source and clone hash is DADD8DCFB7ABBBB291E5975286413CF1C489C793C8E640D33C181112DF38835F. Captured absolute settings, workspace, and screenshot paths inside the acquisition metadata refer to retry-r5 and are historical paths.

The run evidence reports isolated child settings roots, no preference toggles, no file dialogs, and the normal registry settings key absent after capture. CTest #622 was not run; its existing output directory contained 39 files. No whole-page visual acceptance or pixel-parity claim is made. The PNGs are physical native-popup dimensions, not 1024 x 720 logical images.