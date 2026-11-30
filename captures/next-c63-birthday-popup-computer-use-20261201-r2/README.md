# C63 CUA evidence package

Task ID: C63

This package records live Next and Legacy observations of the Teacher Birthday calendar popup in isolated test workspaces.

## Result

The C63 candidate is accepted on its published Windows popup-placement gate: the popup was visibly observed in both variants, immediately below the Birthday field with aligned left edges and no clipping. The independent review found no placement or style tolerance in the gate.

The interaction run remains partial for Next dismissal/close. Legacy was dismissed with Escape and Birthday remained Not set. Next dismissal and discard completion could not be fully verified after the Computer Use user-input guard; its process later stopped and its workspace hash remained unchanged. Both popups overlap the Connectivity card. Next measures 415×246 and is translucent; Legacy measures 242×197 and is opaque. No placement or style tolerance was specified or applied.

## Files

- evidence.json: placement, display/work-area geometry, hashes, status and limitations.
- actions.json: live action sequence, guard and close uncertainty.
- preflight.json: launch records, isolated environment roots, profile files and host checks.
- launch-record-next.json and launch-record-legacy.json: raw isolated launcher records.
- settings-next-ClassMngr.ini and settings-legacy-ClassMngr.ini: settings written under isolated profile roots.
- next-popup-full-window.jpg and next-popup-calendar-region.jpg: live Next popup capture.
- legacy-popup-full-window.jpg and legacy-popup-calendar-region.jpg: live Legacy popup capture.
- legacy-after-escape.jpg: Legacy popup dismissed; Birthday remains Not set.
- Accessibility text files accompany the screenshots.
- SHA256SUMS hashes package files and excludes itself.

## Containment

Application environment roots pointed under build/computer-use-test/profiles/{next,legacy}. The app-specific host AppData directories existed but contained no files. HKCU/Software/PaperCloud/ClassMngr was absent. Both C63 disposable files matched their source SHA-256 after the runs.

The Next run had an in-memory clear-icon click and a later observed Birthday value of December 2 during the guarded interval. The tester did not send date-selection input or save profile changes; the workspace hash remained unchanged. A verified Escape dismissal or Discard click is not claimed. This close-state limitation does not fail the popup-placement gate.
