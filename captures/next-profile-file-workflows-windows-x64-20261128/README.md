# C54 Profile File Workflow Visuals — Windows x64

This package contains synthetic Qt offscreen captures of the Legacy MainWindow and production Next ApplicationBootstrap profile-file workflows.

## Matrix

- Four appearance contexts: `en_US/light`, `en_US/dark`, `ko_KR/light`, and `ko_KR/dark`.
- Nine workflow states per context: new replacement, open profile, dirty-close resolution, Save As, export, populated recent files, cleared recent files, recovery selection, and schema-v6 database open.
- Each workflow state has Legacy and Next captures: 9 × 4 × 2 = 72 PNGs.
- Each context also has a Next-only New Profile confirmation capture: 4 PNGs.
- Total: 76 PNGs, all 1024×720.

The paired images show the same synthetic fixture and workflow state where applicable. They are not a measured pixel-parity comparison. Captures use Qt's offscreen platform and Fusion style; no native Windows dialogs or physical display rendering were tested.

## Visual review notes

The Legacy and Next shells and file-dialog presentations have visible layout differences; this package makes no pixel-parity claim. In Korean Next captures, explanatory copy in the New Profile confirmation, dirty-close prompt, and recovery selection remains in English. Those differences are preserved and recorded here for review.

`capture-manifest.json` records each image's state, locale, theme, dimensions, byte size, and SHA-256, along with host, Qt, offscreen, Fusion, and fixture metadata. `package-provenance.json` records the source revision and capture commands. `SHA256SUMS.txt` covers package files other than itself.
