# Phase 10 Computer Use Handoff — 2026-12-03

## Resume baseline

- Branch: `Qt-Rewrite`; resume from source commit `34a0401f30fc9cdbd4b22f138c7156533914eec6`.
- C67 is accepted for the scoped Windows x64 native-print workflow. The isolated Next app printed the PowerPoint Shortcuts fixture through Microsoft Print to PDF; the three-page A4 output was rendered and reviewed. See the [C67 evidence package](../../captures/next-c67-native-print-computer-use-20261203-r1/README.md).
- The evidence package records runtime source HEAD `d01f1a7f5e6991bcf86d91e4ef5dd7ba84381411`. The commits through current HEAD `34a0401` change plan/documentation only; no `src/` files differ. Preserve this artifact provenance when citing C67.

## Open acceptance work

**C68 — Speaking Evaluation PowerPoint handoff**

1. Resume with the current source in the isolated Next Computer Use runtime and the positional Speaking Evaluation fixture `docs/qt-rewrite/visual-baseline/release/large-speaking-evaluation-boundary/generated-large-speaking-evaluation.tps`.
2. Invoke the actual exporter and type an absolute isolated output path directly in its batch dialog; avoid **Choose…** and individual PDF save dialogs.
3. Record the pre-existing PowerPoint process state, then prove any newly created PowerPoint process/window belongs to this ClassMngr handoff. Inspect the resulting deck in that process. Accept only with current-source workflow and process-ownership evidence.

**C70 — Windows browser and Explorer handlers**

1. Use the production URL handler to open a unique HTTPS target; capture the visible browser identity and verify it is the current default browser and that the target URL is navigated.
2. Use the production folder handler on an isolated test folder; verify the visible Explorer view resolves to the folder's full path, not only its leaf name. The earlier C70 evidence-package directories referenced by the tracker are absent from this checkout.

See the [Phase 10 plan](11-Phase-10-Visual-Behavioral-and-Cross-Platform-Parity.md), [progress log](11-Phase-10-Progress-Log.md), and [current slice tracker](Current-Slice-Batches.md) for canonical requirements and status. Record source identity and evidence with each resumed result.

## Exit-gate context

Phase 10 remains In progress: C68 and C70 are open, C71–C76 still require their specified native/current-source runtime or cross-platform UI evidence, and the phase exit gate requires all v1 differences to be eliminated or approved and no required feature, workflow, output, language, theme, or platform behavior to be missing. C67 acceptance alone does not close the phase.

Phase 9 also remains In progress and incomplete. P9-17/P9-18 remain failed and unaccepted for Phase 14; deferred work includes P9-19 plateau cleanup, conditional P9-20, P9-21, full Windows x64 Debug CTest, and final packaged Release gates. See the [Phase 9 plan](10-Phase-9-Windows-Memory-Hardening.md).

