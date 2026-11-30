# C63 Teacher Birthday popup placement attempt

Task ID: `c63_birthday_popup_attempt`

## Outcome

Blocked before launch. Computer Use `sky.list_apps()` and `sky.list_windows()` showed that the installed Legacy ClassMngr entry was not running and had no windows; no Next app entry or window was present. The app cannot be safely launched from this session because `LaunchApp` accepts only an app id/path and cannot set the isolated settings/data roots. The Tester therefore stopped before launching either app.

No popup was opened, no UI input was sent, and no screenshots were captured. Actual popup placement remains unobserved, so C63 is blocked and unaccepted. The desktop coordinates below are read-only host geometry, not popup evidence.

## Scope and code path

The Legacy birthday calendar is opened from `BirthdayDateEdit::showCalendar()` in `src/features/teacher/ui/teacher_info_page.cpp`. The Next calendar is opened from `TeacherBirthdayDateEdit::showCalendar()` in `src/next/ui/teacher_profile_page.cpp`; the field object name is `birthdayEdit`, and the Next calendar object name is `teacherBirthdayCalendar`. The existing implementations position the calendar below the birthday field.

Build and executable provenance for both variants is recorded in the [C62 current-source preflight](../next-c62-signature-picker-computer-use-20261201-r1/README.md); no build was run for C63.

## Display geometry

- Primary `DISPLAY2`: origin `(0, 0)`, screen `3072 × 1728`, work area `3072 × 1680`.
- Secondary `DISPLAY1`: origin `(3840, 1136)`, screen `2560 × 1440`, work area `2560 × 1392`.

See `ui/targetability.json` and `ui/display-geometry.json`. No product behavior was observed.