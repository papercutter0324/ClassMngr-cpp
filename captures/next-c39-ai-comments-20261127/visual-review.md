# C39 Windows x64 visual review

All 16 accepted PNGs were inspected individually after the focused CTest #332 run. The page, prompt, batch selection, and batch response review states are readable in English (`en_US`) and Korean (`ko_KR`) under both light and dark themes. Labels, synthetic row names, selection checkboxes, prompt text, response text, review rows, and actions remain legible; light and dark palettes are distinct.

The captures are synthetic Qt offscreen presentation evidence at the sizes recorded in `manifest.json`. They make no native-window, physical-printer, or pixel-parity claim. No hosted AI, live provider, browser, or user external application was contacted; the test harness uses injected clipboard and URL callbacks.

Privacy boundary: the prompt builder redacts literal case-insensitive matches for known student name spellings and supplied additional names. Nicknames or spelling variants not present in those inputs may remain. The UI message that student names are removed must not be read as a guarantee of comprehensive de-identification.
