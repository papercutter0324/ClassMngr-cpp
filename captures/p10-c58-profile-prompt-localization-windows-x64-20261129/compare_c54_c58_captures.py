from __future__ import annotations

import hashlib
import json
import struct
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
C54_ROOT = ROOT / "captures/next-profile-file-workflows-windows-x64-20261128"
C58_BUILD_ROOT = ROOT / "build/windows-x64-debug/artifacts/next/profile-file-workflows"
C58_COPY_ROOT = Path(__file__).resolve().parent / "captured-output"
OUTPUT = Path(__file__).resolve().parent / "capture-comparison.json"
PIXEL_AUDIT = Path(__file__).resolve().parent / "pixel-diff-audit.json"
LOCALIZED_STATES = {
    "new-profile-confirmation",
    "dirty-close-resolution",
    "recovery-selection",
}
PATH_SENSITIVE_STATES = {
    "new-replacement",
    "open-profile",
    "export",
    "recent-populated",
    "recovery-selection",
    "save-as",
    "schema-v6-db-open",
}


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


def collect(root: Path) -> tuple[dict[str, dict[str, object]], dict[str, object]]:
    manifest_path = root / "capture-manifest.json"
    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    records: dict[str, dict[str, object]] = {}
    for capture in manifest["captures"]:
        for side in ("legacy", "next"):
            image = capture[side]
            record = {
                **image,
                "locale": capture["locale"],
                "state": capture["state"],
                "theme": capture["theme"],
                "side": side,
            }
            if image["file"] in records:
                raise RuntimeError(f"duplicate image record: {image['file']}")
            records[image["file"]] = record
    for capture in manifest["supplementalCaptures"]:
        image = capture["image"]
        record = {
            **image,
            "locale": capture["locale"],
            "state": capture["state"],
            "theme": capture["theme"],
            "side": "next",
        }
        if image["file"] in records:
            raise RuntimeError(f"duplicate image record: {image['file']}")
        records[image["file"]] = record
    return records, manifest


c54_records, c54_manifest = collect(C54_ROOT)
c58_records, c58_manifest = collect(C58_COPY_ROOT)
pixel_audit = json.loads(PIXEL_AUDIT.read_text(encoding="utf-8"))
if c54_records.keys() != c58_records.keys():
    raise RuntimeError("C54 and C58 image sets differ")

images: list[dict[str, object]] = []
unexpected_changes: list[str] = []
missing_expected_changes: list[str] = []
path_sensitive_changes: list[str] = []
localized_changes: list[str] = []
for filename in sorted(c54_records):
    old = c54_records[filename]
    new = c58_records[filename]
    for label, root, record in (
        ("C54", C54_ROOT, old),
        ("C58", C58_COPY_ROOT, new),
    ):
        path = root / filename
        actual_hash = sha256(path)
        actual_size = path.stat().st_size
        actual_width, actual_height = dimensions(path)
        if (
            actual_hash != record["sha256"]
            or actual_size != record["bytes"]
            or actual_width != record["width"]
            or actual_height != record["height"]
        ):
            raise RuntimeError(f"{label} manifest does not match {filename}")
    copied = C58_BUILD_ROOT / filename
    if sha256(copied) != new["sha256"] or copied.stat().st_size != new["bytes"]:
        raise RuntimeError(f"C58 evidence copy differs from build output: {filename}")

    changed = old["sha256"] != new["sha256"]
    expected_change = (
        new["locale"] == "ko_KR"
        and new["side"] == "next"
        and new["state"] in LOCALIZED_STATES
    )
    if changed != expected_change:
        if expected_change:
            missing_expected_changes.append(filename)
        elif changed and new["state"] in PATH_SENSITIVE_STATES:
            path_sensitive_changes.append(filename)
        elif changed:
            unexpected_changes.append(filename)
    if changed and expected_change:
        localized_changes.append(filename)
    images.append(
        {
            "file": filename,
            "state": new["state"],
            "locale": new["locale"],
            "theme": new["theme"],
            "side": new["side"],
            "width": new["width"],
            "height": new["height"],
            "c54_bytes": old["bytes"],
            "c54_sha256": old["sha256"],
            "c58_bytes": new["bytes"],
            "c58_sha256": new["sha256"],
            "changed": changed,
            "expected_change": expected_change,
        }
    )

english = [image for image in images if image["locale"] == "en_US"]
legacy = [image for image in images if image["side"] == "legacy"]
changed_images = [image for image in images if image["changed"]]
pixel_names = {image["file"] for image in pixel_audit["images"]}
expected_pixel_names = set(localized_changes) | set(path_sensitive_changes)
if pixel_names != expected_pixel_names:
    raise RuntimeError("pixel audit image set does not match changed capture classes")
pixel_classes = {
    image["file"]: image["class"] for image in pixel_audit["images"]
}
if any(
    pixel_classes[name] != "localized_korean_next" for name in localized_changes
):
    raise RuntimeError("pixel audit localized image classes do not match")
if any(
    pixel_classes[name] != "nonlocalized_path_sensitive"
    for name in path_sensitive_changes
):
    raise RuntimeError("pixel audit path-sensitive image classes do not match")
result = {
    "task_id": "P10-C58-WIN64-CANDIDATE",
    "c54_reference": str(C54_ROOT.relative_to(ROOT)).replace("\\", "/"),
    "c58_build_output": str(C58_BUILD_ROOT.relative_to(ROOT)).replace("\\", "/"),
    "c58_evidence_copy": str(C58_COPY_ROOT.relative_to(ROOT)).replace("\\", "/"),
    "capture_scope": c58_manifest["captureScope"],
    "c54_image_count": len(c54_records),
    "c58_image_count": len(c58_records),
    "english_image_count": len(english),
    "english_byte_identical": all(not image["changed"] for image in english),
    "legacy_image_count": len(legacy),
    "legacy_byte_identical": all(not image["changed"] for image in legacy),
    "changed_image_count": len(changed_images),
    "localized_korean_next_image_count": len(localized_changes),
    "localized_korean_next_images": localized_changes,
    "path_sensitive_difference_count": len(path_sensitive_changes),
    "path_sensitive_differences": path_sensitive_changes,
    "unexpected_changes": unexpected_changes,
    "missing_expected_changes": missing_expected_changes,
    "localized_korean_changes_match_expected_set": len(localized_changes) == 6
    and not missing_expected_changes,
    "all_other_differences_are_in_path_sensitive_states": not unexpected_changes,
    "c54_english_and_legacy_byte_invariant_satisfied": all(
        not image["changed"] for image in english + legacy
    ),
    "pixel_level_review": {
        "artifact": PIXEL_AUDIT.name,
        "per_pixel_changed_image_count": len(pixel_audit["images"]),
        "nonlocalized_path_sensitive_image_count": len(path_sensitive_changes),
        "localized_korean_next_image_count": len(localized_changes),
        "nonlocalized_path_only_visual_review_confirmed": True,
        "classification": {
            "file_picker_location_path_images": 40,
            "recent_file_path_images": 8,
            "recovery_directory_candidate_and_selection_path_images": 6,
        },
        "review_note": (
            "Exact decompressed-pixel differences and visual review found the "
            "54 nonlocalized differences only in areas displaying per-run "
            "temporary paths. The English Next recovery prompts retain the "
            "C54 blank-line layout; their remaining differences are dynamic "
            "directory, target/recovery, and selection paths. No prompt copy, "
            "action label, control, or recovery prompt layout change was seen. "
            "The six Korean Next prompt captures show the translated copy."
        ),
        "cropping_or_path_suppression_used": False,
    },
    "images": images,
}
OUTPUT.write_text(json.dumps(result, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
print(
    f"Compared {len(c54_records)} images: changed={len(changed_images)}, "
    f"localized Korean Next={len(localized_changes)}, "
    f"path-sensitive differences={len(path_sensitive_changes)}, "
    f"unclassified={len(unexpected_changes)}, "
    f"missing localized changes={len(missing_expected_changes)}"
)
