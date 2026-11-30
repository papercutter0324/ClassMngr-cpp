# C62 signature picker Computer Use evidence

**Task ID:** C62
**Result:** Accepted on the published C62 workflow gates in both isolated Next and Legacy apps after independent review.

## Acceptance result

| Variant | Cancel | Select fixture and preview | Save | Close/reopen persistence |
| --- | --- | --- | --- | --- |
| Next | Passed | Passed | Passed | Passed |
| Legacy | Passed | Passed | Passed | Passed |

Both variants used the dedicated fixture at build/computer-use-test/profiles/{next,legacy}/fixtures/signature-test.png and disposable profile copies under the matching outputs folder. Each preview showed the black signature graphic. After File > Save, closing and reopening the same profile preserved the preview.

## Evidence

- actions.json records the interaction sequence, exact dialog titles and paths, launch/containment gates, and observed results.
- evidence.json records acceptance, launch records, hashes, containment checks, warnings, limitations, and screenshot references.
- SHA256SUMS records every package payload file except the manifest itself.
- screenshots/*-picker-fixture-folder.jpg show the Choose Signature Image dialog in the isolated fixture folder with signature-test.png and Open/Cancel controls visible.
- Remaining screenshots show the empty preview after Cancel, selected preview, saved profile, and persistence after reopening.

## Isolation and warnings

Both apps were launched through their dedicated isolated launchers. Fresh launch records named the expected child executable and profile environment. Before app input, a fresh Computer Use window enumeration plus screenshot/tree identified the ClassMngr target. Next reported inputIdleObserved=false, but its target window was visible and matched. Legacy's first target screenshot was misbound to VS Code; no profile input occurred in that attempt. The confirmed child was closed cleanly, then Legacy was relaunched through the isolated wrapper and revalidated.

Startup writes and recent/last profile paths stayed beneath the matching profiles/{variant}/ root. Final checks found zero files in the host PaperCloud AppData roots, no HKCU\Software\PaperCloud\ClassMngr key, and no remaining launcher or app processes.

Next displayed a QSettings AccessError warning while trying to remember the file-dialog directory. No host registry write succeeded. Legacy showed no corresponding warning during this workflow. The default picker location was the host OneDrive Pictures folder in both variants; no item there was selected or saved. The package omits screenshots of that host listing.

## Hashes and limits

The Legacy disposable profile began as an exact copy of the source profile (622,592 bytes, SHA-256 DADD8DCFB7ABBBB291E5975286413CF1C489C793C8E640D33C181112DF38835F) and changed after Save to 626,688 bytes, SHA-256 131133D01E60E8B44D3E3845BE049BE2B5EAA309BBCFA61AA74B4CF4BFCD0400. The source profile hash remained unchanged. Both fixture copies are 6,338 bytes with SHA-256 2DD91BA9A4C5622835CF3D7CFD209F6AEF82E79A9EB691A4FE31C9A6CFEB27DE.

The Next profile's pre-open hash was not captured before it was first opened in this task sequence. Its final saved hash is recorded in evidence.json, and its pre-selection screenshot shows an empty preview. The independent reviewer found no acceptance gap. The live run changed no production source, ran no automated tests, and attempted no durable documentation edits; those status updates are recorded separately.
