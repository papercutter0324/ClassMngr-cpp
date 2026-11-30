# C67 native printing Computer Use attempt

Task ID: `c67_native_print_attempt`

## Outcome

Blocked before opening a native print dialog. The fresh Computer Use inventory showed the installed Legacy `ClassMngr` app entry was not running and had no windows; no `ClassMngrNext` app entry or window was present. The launch API cannot supply the isolated settings/data environment needed to avoid the ordinary user profile, so neither app was launched.

No `PdfPrintDialog` or `QPrintDialog` was opened. No UI input, screenshot, native print job, or physical print was produced. C67 remains blocked and unaccepted.

## Printer preflight

The read-only registry inventory lists Microsoft Print to PDF on `PORTPROMPT:` and OneNote on `nul:`; the Spooler service is running. `Get-Printer` and `Win32_Printer` queries returned access denied, so queue usability is unverified. No physical printer is known. The controlled PDF destination was not exercised and no job was submitted.

The production path opens `PdfPrintDialog::exec()` / `QPrintDialog::exec()` in `src/ui/shared/printing/pdf_print_service.cpp`. Current-source build provenance is in the [C62 package](../next-c62-signature-picker-computer-use-20261201-r1/README.md).

See [targetability.json](ui/targetability.json) and [printer-inventory.json](printing/printer-inventory.json). No product behavior was observed.