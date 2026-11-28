from __future__ import annotations

import hashlib
import json
import shutil
import struct
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
PACKAGE_ROOT = Path(__file__).resolve().parent
C54_ROOT = ROOT / "captures/next-profile-file-workflows-windows-x64-20261128"
C58_RAW_ROOT = PACKAGE_ROOT / "captured-output"
DESTINATION = PACKAGE_ROOT / "selected-captures"
PROVENANCE_OUTPUT = PACKAGE_ROOT / "selected-capture-provenance.json"
STATES = (
    "new-profile-confirmation",
    "dirty-close-resolution",
    "recovery-selection",
)
LOCALES = ("en_US", "ko_KR")
THEMES = ("light", "dark")


def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def dimensions(path: Path) -> tuple[int, int]:
    with path.open("rb") as stream:
        header = stream.read(24)
    if header[:8] != b"\x89PNG\r\n\x1a\n" or len(header) != 24:
        raise RuntimeError(f"not a PNG image: {path}")
    return struct.unpack(">II", header[16:24])


def collect(root: Path) -> dict[str, dict[str, object]]:
    manifest = json.loads(
        (root / "capture-manifest.json").read_text(encoding="utf-8")
    )
    records: dict[str, dict[str, object]] = {}
    for capture in manifest["captures"]:
        for side in ("legacy", "next"):
            image = capture[side]
            records[image["file"]] = {
                **image,
                "locale": capture["locale"],
                "state": capture["state"],
                "theme": capture["theme"],
                "side": side,
            }
    for capture in manifest["supplementalCaptures"]:
        image = capture["image"]
        records[image["file"]] = {
            **image,
            "locale": capture["locale"],
            "state": capture["state"],
            "theme": capture["theme"],
            "side": "next",
        }
    return records


c54 = collect(C54_ROOT)
c58 = collect(C58_RAW_ROOT)
if DESTINATION.exists():
    raise RuntimeError(f"selected capture output already exists: {DESTINATION}")
DESTINATION.mkdir()

records: list[dict[str, object]] = []
for state in STATES:
    for locale in LOCALES:
        for theme in THEMES:
            sides = ("next",) if state == "new-profile-confirmation" else (
                "legacy",
                "next",
            )
            for side in sides:
                prefix = f"{side}-{state}-{locale}-{theme}.png"
                if state == "new-profile-confirmation":
                    prefix = f"next-{state}-{locale}-{theme}.png"
                source_package = (
                    "C58 raw CTest"
                    if locale == "ko_KR" and side == "next"
                    else "C54 reference package"
                )
                source_root = C58_RAW_ROOT if source_package == "C58 raw CTest" else C54_ROOT
                source_record = c58[prefix] if source_package == "C58 raw CTest" else c54[prefix]
                destination = DESTINATION / prefix
                shutil.copyfile(source_root / prefix, destination)
                actual_hash = sha256(destination)
                width, height = dimensions(destination)
                if (
                    actual_hash != source_record["sha256"]
                    or destination.stat().st_size != source_record["bytes"]
                    or width != source_record["width"]
                    or height != source_record["height"]
                ):
                    raise RuntimeError(f"selected capture copy did not verify: {prefix}")

                baseline_record = c54[prefix]
                changed_from_c54 = actual_hash != baseline_record["sha256"]
                expected_change = locale == "ko_KR" and side == "next"
                if changed_from_c54 != expected_change:
                    raise RuntimeError(
                        f"unexpected selected capture hash state: {prefix} "
                        f"changed={changed_from_c54}, expected={expected_change}"
                    )
                records.append(
                    {
                        "file": prefix,
                        "state": state,
                        "locale": locale,
                        "theme": theme,
                        "side": side,
                        "width": width,
                        "height": height,
                        "bytes": destination.stat().st_size,
                        "sha256": actual_hash,
                        "source_package": source_package,
                        "source_path": str((source_root / prefix).relative_to(ROOT)).replace(
                            "\\", "/"
                        ),
                        "c54_reference_sha256": baseline_record["sha256"],
                        "changed_from_c54": changed_from_c54,
                    }
                )

result = {
    "task_id": "P10-C58-WIN64-CANDIDATE",
    "scope": "Three Next prompt states across en_US/ko_KR and light/dark; Legacy counterparts for dirty-close and recovery.",
    "capture_scope": "Synthetic Qt offscreen captures; no native Windows dialog or pixel-parity claim.",
    "selected_image_count": len(records),
    "updated_korean_next_image_count": sum(
        record["changed_from_c54"] for record in records
    ),
    "english_and_legacy_images_byte_identical_to_c54": all(
        not record["changed_from_c54"]
        for record in records
        if record["locale"] == "en_US" or record["side"] == "legacy"
    ),
    "copy_policy": "English and Legacy selected images are copied from the C54 reference after byte comparison; Korean Next selected images are copied from the C58 raw CTest output.",
    "images": records,
}
PROVENANCE_OUTPUT.write_text(
    json.dumps(result, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
)
print(
    f"Created {len(records)} selected images; "
    f"translated Korean Next images={result['updated_korean_next_image_count']}; "
    f"English and Legacy byte-identical={result['english_and_legacy_images_byte_identical_to_c54']}"
)
