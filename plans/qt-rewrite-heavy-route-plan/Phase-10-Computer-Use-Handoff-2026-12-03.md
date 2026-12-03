# Phase 10 Computer Use Handoff — 2026-12-03

## Resume baseline

- Branch: `Qt-Rewrite`; resume from source commit `34a0401f30fc9cdbd4b22f138c7156533914eec6`.
- C67 is accepted for the scoped Windows x64 native-print workflow. The isolated Next app printed the PowerPoint Shortcuts fixture through Microsoft Print to PDF; the three-page A4 output was rendered and reviewed. See the [C67 evidence package](../../captures/next-c67-native-print-computer-use-20261203-r1/README.md).
- The evidence package records runtime source HEAD `d01f1a7f5e6991bcf86d91e4ef5dd7ba84381411`. The commits through current HEAD `34a0401` change plan/documentation only; no `src/` files differ. Preserve this artifact provenance when citing C67.

## Completed scoped acceptance work — 2026-12-04

**C68 — Speaking Evaluation PowerPoint handoff**

Accepted on the live Windows x64 workflow. The current-source isolated Next
runtime used `docs/qt-rewrite/visual-baseline/release/large-speaking-evaluation-boundary/generated-large-speaking-evaluation.tps` and the batch dialog's absolute isolated output path. PowerPoint was absent before export. The automation's ownership gate refuses pre-existing COM/PID instances, opened the generated report in a visible PowerPoint window, and produced a 25-PDF ZIP. See the [C68 evidence package](../../captures/next-c68-speaking-evaluation-powerpoint-20261204/README.md).

**C70 — Windows browser and Explorer handlers**

Accepted on the live Windows x64 workflow. The production Qt adapter opened a
unique loopback HTTP target and a unique HTTPS target in Firefox. The
production folder handler opened an isolated proof folder in Explorer with
its full path visible. See the [C70 evidence package](../../captures/next-c70-windows-default-handlers-20261204/README.md).

See the [Phase 10 plan](11-Phase-10-Visual-Behavioral-and-Cross-Platform-Parity.md), [progress log](11-Phase-10-Progress-Log.md), and [current slice tracker](Current-Slice-Batches.md) for canonical requirements and status. Record source identity and evidence with each resumed result.

## Exit-gate context

Phase 10 remains In progress: C68 and C70 are accepted on their scoped Windows x64 criteria; C71–C76 still require their specified native/current-source runtime or cross-platform UI evidence, and the phase exit gate requires all v1 differences to be eliminated or approved and no required feature, workflow, output, language, theme, or platform behavior to be missing. C67-C70 acceptance alone does not close the phase.

Phase 9 also remains In progress and incomplete. P9-17/P9-18 remain failed and unaccepted for Phase 14; deferred work includes P9-19 plateau cleanup, conditional P9-20, P9-21, full Windows x64 Debug CTest, and final packaged Release gates. See the [Phase 9 plan](10-Phase-9-Windows-Memory-Hardening.md).

