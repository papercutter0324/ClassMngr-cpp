# C58 Next Profile Prompt Localization — Windows x64

Task ID: `P10-C58-WIN64-CANDIDATE`

The implementation, focused tests, standard Windows x64 build, and visual
capture CTest completed. The application layer carries source templates and
typed arguments without Qt; `QtUserPromptPresenter` resolves those values in
the dedicated `NextUserPromptPresenter` translation context. Candidate paths
and filenames remain literal arguments.

## Build and focused CTests

Build configuration: `build/windows-x64-debug`, Debug, Windows x64.

```text
cmake --build build/windows-x64-debug --config Debug --target ClassMngrNextPromptPresenterTests ClassMngrNextUnsavedChangesResolutionTests ClassMngrNextBootstrapTests ClassMngrProfileFileWorkflowVisualCapture --parallel 4
```

The build passed. Its first sandboxed attempt stopped in MSBuild `ZERO_CHECK`
because `FileTracker` reported access denied. The elevated retry then reached
the resource baker, which correctly rejected an old owned stage whose
inventory hash was stale. That stage self-validated against its own manifest
and was preserved as a sibling under
`build/windows-x64-debug/generated/ClassMngrNext/Resources.pre-c58-preserved-20261129`.
The subsequent standard build passed and baked the current resource inventory.
The three initial build logs retain that attempt history.

| CTest registration | Test | Result |
| ---: | --- | --- |
| 214 | `ClassMngrNextProfileClosePromptFlowTests` | Passed |
| 215 | `ClassMngrNextInterruptedRecoveryPromptFlowTests` | Passed |
| 254 | `ClassMngrNextUnsavedChangesResolutionTests` | Passed; includes the toolkit-neutral New Teacher Profile request/cancel assertion |
| 262 | `ClassMngrNextPromptPresenterTests` | Passed; exact Korean copy, template substitution, literal path placeholders, action roles, default/Escape behavior, and cancellation were checked |
| 630 | `ClassMngrProfileFileWorkflowVisualCapture` | Passed; 76 PNGs, 9 states, four locale/theme contexts, 1024×720 |

The initial sandboxed bootstrap CTests also exited without diagnostics; the
same four focused tests passed when rerun with the Windows access required by
the Qt bootstrap fixtures. Commands and test registration details are in
`ctest-registration-config-debug.txt` and the CTest logs.

For the spacing correction, the first rebuild regenerated the translation QM
but the resource baker rejected the tracked inventory because the Korean TS
had changed after the prior inventory generation. The Phase 4 JSON was then
regenerated and `--check` passed. The next build rejected the old generated
resource stage because its manifest belonged to the prior inventory; it was
validated against its own manifest and preserved at
`build/windows-x64-debug/generated/ClassMngrNext/Resources.pre-spacing-fix-preserved-20261129`
(manifest SHA-256 `b92f80592c3c1a20639c1f227f634bd0c7c388feb3b8c07aee971feefd2919c6`).
The retry passed and baked 192 direct resources plus 7 generated runtime
inputs. Its log is `windows-x64-debug-spacing-fix-build-retry.log`.

The final focused rerun passed CTest #215
(`ClassMngrNextInterruptedRecoveryPromptFlowTests`) and #262
(`ClassMngrNextPromptPresenterTests`). Capture CTest #630
(`ClassMngrProfileFileWorkflowVisualCapture`) also passed. Exact commands are
in the corresponding `spacing-fix-*-ctest.log` files.

## Capture comparison and provenance

The C54 reference is
`captures/next-profile-file-workflows-windows-x64-20261128`. The standard
CTest output directory is
`build/windows-x64-debug/artifacts/next/profile-file-workflows`. Before the
first C58 rerun, all 77 destination files were copied to
`preexisting-capture-destination/` and hashed in
`preexisting-capture-destination-sha256.json`; all 76 pre-run PNG hashes
matched C54. Before the spacing-fix rerun, the current 77 C58 files were copied
to `pre-spacing-fix-c58-output/` and hashed in
`pre-spacing-fix-c58-output-sha256.json`. Every pre-run source and preserved
hash matched. The previous C58 evidence copy and focused selection are also
retained under `pre-spacing-fix-evidence-copy/`,
`pre-spacing-fix-selected-captures/`, and
`pre-spacing-fix-selected-capture-provenance.json`. The final post-run 77-file
output is preserved in `captured-output/` with its `capture-manifest.json`.

The final raw C54-to-C58 comparison in `capture-comparison.json` records 76
images:

- Six Korean Next images in the three requested states changed and render the
  translated prompts.
- Fifty-four other image hashes differ in path-sensitive states. The fixture
  uses `QTemporaryDir`, so displayed paths vary between runs.
  `pixel-diff-audit.json` compares decompressed image pixels for all 60 changed
  images. The 54 nonlocalized differences occur in areas displaying dynamic
  paths: 40 file-picker location values, 8 recent-file values, and 6 recovery
  directory/target/recovery or selection paths. The two English Next recovery
  captures retain the C54 blank-line layout and differ only in those displayed
  paths. Visual review found no non-path prompt copy, action-label, or control
  change. File-picker and Recent Files containers can naturally size around
  their displayed path strings; the comparison does not crop or mask those
  areas. There are no unclassified differences. Raw English and Legacy sets
  are **not byte-identical**; this package makes no byte-parity claim.
- The raw CTest capture scope is synthetic Qt offscreen; no native Windows
  dialog or pixel-parity claim is made.

For focused prompt review, `selected-captures/` contains 20 images across the
requested locale/theme matrix plus the Legacy dirty-close and recovery
counterparts. `selected-capture-provenance.json` records each exact source and
hash. It uses 14 byte-invariant English/Legacy images from C54 and six fresh
Korean Next prompt images from the final C58 run. The Korean recovery prompt
keeps a blank line between the path label and dynamic paths. This curated set
is a review artifact and does not imply raw C58 English or Legacy byte
identity.

## Source and translation status

The source diff is `source.diff`; it covers the prompt text value contract, the
three Next flow requests, presenter resolution, focused flow/presenter tests,
CTest registration, Korean catalog entries, the generated Phase 4 JSON, and
the refreshed Phase 4 Markdown aggregate. No files under `agent_docs/` or the
pre-existing C57 attempt package were changed. No Git staging or commit was
performed.

Current hashes:

- `resources/assets/translations/ClassMngr_ko_KR.ts` —
  `9a5f0d14f6e5ba71123403c2544d167b95a5ea759196eec291815234cce2f37d`
- Generated `ClassMngr_ko_KR.qm` —
  `89a06d02db8cf8af7a39e2bbfe76535c7d3477a650889890c0687a14cee8d63d`
- `docs/qt-rewrite/phase-4-resource-inventory.json` —
  `b5be6d24f60948ed1cd4a8c7789c88387b62ac11e8f42cc803e8bcfe9b8e71f1`
- `scripts/phase4/generate_resource_inventory.py` —
  `5a1027c736330ce3b78524d5b8fd4e2b3972d5ececaca1b5e00f8e25b1842a0e`
- `docs/qt-rewrite/phase-4-resource-inventory.md` —
  `615c61d8a401eef53bba6614abf3d0d11d530495963669fc092c15e10d0a72c4`
- `source.diff` (61,314 bytes) —
  `29259576b927ce04b76990e0026a2f48a4b0a2c689e82af8f4f79c938509b4d9`
- C58 raw capture manifest —
  `c25fc6473feb15f6c2b799cacf6a74693b338f8265b1ae97fbb31bbf83e1cdaf`
- C54/C58 raw comparison —
  `dfc03501c3069d58dc476680efb4a039bf84a0cfd5a490ec9ce1a7ad673b49f6`
- Per-pixel difference audit —
  `8a090295e7a82110b4b52037e57e5d347f026b6c8bbbe2d56e08fe5f8e093a46`

The inventory generator and `--check` passed. The Phase 4 Markdown aggregate
was refreshed against the generated JSON: 232 resource assets and
68,665,334 exact source bytes, with 236 tracked paths under `resources/`.
The generator wording now avoids embedding a historical asset count; this
inventory note change does not alter resource records or build outputs.
`package-provenance.json` records the final verification and key artifact
hashes; `SHA256SUMS.txt` covers every package file except itself.
