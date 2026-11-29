# C60 Classes Navigator scope behavior delta

Task: P10-C60-CLASSES-NAVIGATOR-WIN64-CANDIDATE.

This supplemental package closes the one-class behavior gap left by the existing candidate-final package. The original candidate package and its four Next en_US/ko_KR Ã— light/dark captures remain intact. This package adds a controlled fixture with one class lacking a Regular schedule and matched Next/Legacy en_US-light evidence of the Classes page list under both visibility scopes.

## Fixture derivation and isolation

The tracked source fixture is fixture/source-original.tps (622,592 bytes, SHA-256 dadd8dcfb7abbbb291e5975286413cf1c489c793c8e640d33c181112df38835f). A fresh disposable copy initially matched that hash. The only schedule-data transformation was DELETE FROM class_times WHERE class_id = ? with parameter 96; this deleted eight rows for class ID 96, Heavy Fixture Class 096 (M2, Level 01). Counts changed from 96 classes / 768 Regular rows / 0 classes without Regular rows to 96 / 760 / 1. PRAGMA integrity_check returned ok; PRAGMA foreign_key_check returned no rows. Before deletion, class 96 had eight Regular rows and was absent from testing_classes. The fixture contains 24 intensive rows; their table fingerprint is unchanged by the derivation and subsequent scope changes. The initial transform changed only class_times. Detailed read-only counts are in audit/supplemental-verification.json.

Next and Legacy used the same derived workspace copy, whose final bundled SHA-256 is recorded in fixture/derived-workspace-final.tps and fixture/final-workspace-db-snapshot.json. Scope interactions changed the workspace app_settings key classes_navigation_visibility_scope; they did not alter the class or schedule tables. A prior failed Legacy attempt left that value at all_classes, so fixture/legacy-scope-reset.json records the single-row reset to active_schedule before the successful Legacy run. The reset changed only app_settings; class count, 760 Regular rows, and the one scheduleless class remained unchanged.

No source fixture or user workspace was modified. The original source fixture hash was identical before and after the Legacy run. All app processes used package-local CLASSMNGR_SETTINGS_ROOT directories. Their child PEB values were read and matched the expected roots. The SettingsManager source selects PaperCloud/ClassMngr.ini with QSettings::IniFormat when this environment variable is nonempty; its platform registry backend is used only when the variable is empty. The normal HKCU Software/PaperCloud/ClassMngr key was absent at the original candidate preflight and remained absent after this supplemental run. The Legacy en_US/light INI hash was unchanged across the successful run. No file dialogs were opened.

## Observed behavior

The Next app evidence uses the standard Debug executable SHA-256 recorded in build/build-summary.json; that executable matches the audited runtime-stage executable. all-proof and all-proof-relaunch show the target class tab once under All Classes, with persisted DB value all_classes. active-proof and active-proof-relaunch show zero target tabs under Active Schedule, with persisted DB value active_schedule. Each process exited successfully. The screenshot/UI state/DB/environment/completion records are grouped under next/en_US-light/.

The Legacy app started with Active Schedule. Its Navigation Bar preferences image shows the selected radio; after returning to Classes, the target is absent from the UIA tab list (95 tabs) and from the rightmost visible class strip. After choosing All Classes, the Preferences image shows that radio selected; returning to Classes yields 96 tabs and a visible M2 Level 01 â€¢ No time tab at the end of the strip. Restoring Active Schedule returns to 95 tabs with that target absent. The SQLite app_settings value after each change is recorded as active_schedule, all_classes, then active_schedule; the class remains present and has zero Regular rows throughout. The Legacy process exited with code 0 and its final database passed integrity checks.

The Legacy window was maximized through its PID-owned UIA WindowPattern before capture (bounds changed from 1606Ã—1347 to 3858Ã—2118). Screenshots are PID-verified PrintWindow(flags=2) captures of the actual window. Next capture metadata records its own image dimensions and capture path. UIA state and pixel images are both included; UIA IsOffscreen was not treated as sufficient by itself for Legacy tab visibility. The tab strip was scrolled with PID-verified PostMessage and final pixels were inspected.

## Build and tests

The accepted incremental Debug build was completed in build/windows-x64-debug for ClassMngrNextResourcePackage, ClassMngrNext, the policy tests, the Classes Navigator page tests, the workspace store tests, and the typed visibility-preferences port tests. The recorded focused CTests passed 4/4: IDs 307, 337, 349, and 609. Test names, times, and logs are in build/test-summary.json and build/ctest-focused-307-337-349-609.log. The fixed-output visual capture CTest #345 was not run, and this package makes no full-suite claim. No rebuild was performed for this supplemental capture; executable hashes still match the accepted build and no tracked source/test changes are present.

## Scope and limits

This is a one-fixture en_US/light behavior comparison. The earlier four-context Next screenshots remain in the original candidate-final package; this supplement does not repeat all locales/themes. It demonstrates list membership in Next and Legacy and does not claim whole-page pixel parity or native-v1 pixel parity. The Legacy control and page screenshots are captured at a maximized size; no native-v1 comparison was made.

Per-run capture metadata retains the original raw-attempt acquisition paths; package-index.json maps each local copy to that source path and source hash. SHA256SUMS.txt covers every package file except itself.

The extracted UIA, SQLite, and process checks are summarized in audit/supplemental-verification.json.
