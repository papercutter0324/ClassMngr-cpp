# Phase 10 — Visual, Behavioral, and Cross-Platform Parity

Read [00-Start-Here.md](00-Start-Here.md) first for the overall plan, workflow, and phase sequence.

## Mandatory route for new and resumed work

- Use the Heavy route for every task, slice, follow-up, and reopened gate in this phase. `Default route: Heavy` is a binding instruction.
- At each start or resume, explicitly select Heavy and reread this phase plan and [00-Start-Here.md](00-Start-Here.md). Follow the active `AGENTS.md` Heavy-route instructions and `~/.codex/codex_workflow/heavy_route.md`, including their delegation, verification, and deployment-state requirements.
- A new session, handoff, or context reset does not change the route. Do not continue under Light or Medium. If a required Heavy-route step blocks progress, report the blocker before implementation instead of silently switching routes.

## Build and test verification

- Use `build/windows-x64-debug` as the standard local Windows x64 Debug
  build folder for slice work. Reuse this same configured folder across
  slices and phases; do not create slice-, task-, or reviewer-specific build
  folders. Build the affected targets and their dependencies, and let the
  build system recompile changed or out-of-date inputs.
- If a fresh build is needed, empty the applicable standard build folder
  before configuring and building in it. For Windows x64 Debug, keep using
  `build/windows-x64-debug`; do not create a new folder for the fresh build.
  Apply the same rule when changing the build system, toolchain, or
  dependency configuration; when stale artifacts could explain a result;
  or when a phase gate explicitly requires clean-checkout evidence.
- A gate requiring another platform or configuration must use that CMake
  preset's standard `build/<preset-name>` folder and reuse it for that
  preset, rather than creating a slice-specific folder.
- Keep any phase-specific full builds, test suites, platform matrices, and
  packaging checks required by an exit gate. Record whether verification
  used an incremental or fresh build, which targets were built, and which
  tests ran. Describe focused results as focused; do not report them as a
  full-suite pass.

## Status

- Status: In progress
- Default route: Heavy
- Depends on: Phases 7 through 9
- Blocks: Final release qualification
- Owner: Unassigned
- Last updated: 2026-11-30
- Current note: At the user's direction, defer UI-dependent Candidates 61–63
  until the end-of-phase exit gate while continuing independently verifiable
  work. All three remain unaccepted. C61 still needs live Save As, Export, and
  interrupted-recovery evidence. C62 still needs live Legacy/Next signature
  picker interaction and persistence; the default current-source build failed
  at `ZERO_CHECK` with FileTracker `E_ACCESSDENIED`, while the elevated attempt
  is incomplete and existing executables have unverified provenance. C63's
  offscreen captures can verify popup content/layout, but actual Windows desktop
  placement remains open. C64 is accepted on its scoped offscreen criteria;
  C65 is accepted on its scoped Legacy/Next accessibility criteria. C65's
  focused tests passed 3/3 per app and Legacy passed 62/62, while the full Next
  executable had two failures with no pre-change baseline to establish cause.
  Those failures remain unresolved. C66 is accepted on its scoped artifact-level
  criteria. Its 19-page old-reference/Legacy/Next pixel comparison matched;
  native printing and external PDF-reader behavior remain outside that scope.
  C67 is deferred to the end-of-phase exit gate and remains unaccepted: the real
  path opens modal `PdfPrintDialog::exec()`/`QPrintDialog::exec()`, and this
  Windows host has no configured printer or port. Existing print tests use
  test hooks or PDF output and do not qualify native printing; no job was
  submitted. C68 is also deferred and unaccepted: real PowerPoint COM
  activation failed three times with HRESULT `0x80070520` before an app HWND/PID
  or deck open, and no PDFs were produced. C69 is next on resume and has not
  started; the user directed work to stop for handoff. C70–C76 remain in the
  active batch, with next-batch discovery due at C75. See the [progress
  log](11-Phase-10-Progress-Log.md) for evidence-integrity limits. Phase 9
  remains incomplete, and the cross-platform Phase 10 exit gate remains
  open.
  Other page-owned preference surfaces, Schedule table-header clipping in the
  C56 English screenshots, macOS x86_64 runtime, and broader parity gaps remain
  open. See the [current slice-batch tracker](Current-Slice-Batches.md) for
  live scope.

### Slice batches

Use the shared [current slice-batch tracker](Current-Slice-Batches.md) for live work when Phase 10 is active. It contains only the active
batch and the next batch once discovery starts; completed batches are
not archived there.

## Progress log location

Write all historical Phase 10 progress—including implementation and
verification results, decisions, blockers, acceptance findings, and exit-gate
changes—to the [Phase 10 progress log](11-Phase-10-Progress-Log.md), not this
plan. Keep current status, objective, requirements, and contracts here; keep
live batches in the shared tracker.

### Linux Phase 7 coverage intake

Phase 7.5 transfers the missing Linux Phase 7 feature run here. Include focused
Linux verification of migrated Phase 7 behavior in the Linux GCC parity entry
after Phase 8 repairs and requalifies the clean Linux Debug link closure in
8.7.13. This is a focused cross-platform parity requirement; it does not
reopen Phase 7 or require a second full Phase 7 suite.

## Objective

Demonstrate that v2 preserves the current user experience and output across supported platforms while meeting the Windows memory target.

## Memory-safe parity validation

The [Qt Rewrite Memory Hotspot Remediation
Plan](memory-hotspot-remediation-plan.md) changes ownership and allocation,
not the product surface. Parity review must therefore include the large-data
workspace and confirm that model/view delegates, lazy class content, bounded
import review, and chunked output preserve the same visible controls,
ordering, typography, localized text, and generated content.

Do not relax visual comparisons by reducing the large fixture, hiding
records, removing output states, or replacing required assets. Any memory
tradeoff that changes the user-visible result is a parity defect requiring an
owning feature decision.

## Visual parity

For every migrated page and dialog, compare:

- Layout geometry.
- Window and splitter behavior.
- Fonts and text metrics.
- Colors and palettes.
- Icons.
- Spacing.
- Selection states.
- Hover states.
- Focus states.
- Disabled states.
- Table headers and delegates.
- Empty states.
- Error and warning states.
- Loading states.
- Print previews.

Compare:

- English.
- Korean.
- Light theme.
- Dark theme.
- Empty workspace.
- Representative workspace.
- Large-data workspace.

Use screenshot comparisons with a documented tolerance for platform rendering differences. Any tolerance must not hide changed layout, missing controls, or incorrect font selection.

## Behavioral parity

Verify:

- Menus.
- Actions.
- Keyboard shortcuts.
- Context menus.
- Enabled states.
- Permission checks.
- Unsaved-change prompts.
- Import matching.
- Conflict resolution.
- Validation.
- Error recovery.
- Undo and redo where supported.
- File dialogs.
- Recent files.
- Save and save-as.
- Backup behavior.
- External URL behavior.
- Application updates.
- Document catalog metadata-only startup, on-demand QtPdf open/loading/error
  behavior, close/release, and reopen behavior.

## Output parity

Compare:

- PDFs.
- Print previews.
- Printed pages.
- Rosters.
- Speaking-evaluation reports.
- Substitute documents.
- PowerPoint output.
- Exported data.

Use content comparisons as well as visual comparisons. A PDF that looks similar but loses data is not acceptable.

## Platform matrix

Run the parity suite on:

- Windows x64.
- Windows ARM64.
- macOS universal.
- Linux GCC build.

For Linux, include the focused migrated Phase 7 feature verification recorded
in [Linux Phase 7 coverage intake](#linux-phase-7-coverage-intake), in addition
to the visual, behavioral, and output comparisons below.

Verify:

- Installation.
- Resource paths.
- Translation loading.
- Font loading.
- File dialogs.
- Printing.
- URL launching.
- PowerPoint availability behavior.
- Application updater behavior.
- Window state persistence.
- Memory metrics.

## Deliverables

- Visual regression suite.
- Behavioral parity suite.
- Output comparison suite.
- Cross-platform test report.
- Documented platform rendering tolerances.
- Open issue list for every difference.

## Exit gate

All differences from v1 are either eliminated or explicitly approved as intentional product changes.

No required feature, workflow, output, language, theme, or platform behavior is missing.

## Heavy-route requirements

- For every Phase 10 slice, use the heavy route: compare the complete slice
  across the required visual, behavioral, output, and platform dimensions, then
  resolve the owning implementation rather than masking the difference.
- Do not accept compilation as parity.
- Do not replace visual assets to hide memory usage.
- Do not approve platform-specific behavior without a documented reason.
- Do not make a broad redesign while validating a rewrite.
