from __future__ import annotations

import json
import struct
import zlib
from pathlib import Path
from typing import Any


ROOT = Path(__file__).resolve().parents[2]
PACKAGE = Path(__file__).resolve().parent
C54_ROOT = ROOT / "captures/next-profile-file-workflows-windows-x64-20261128"
C58_ROOT = PACKAGE / "captured-output"
COMPARISON = PACKAGE / "capture-comparison.json"
OUTPUT = PACKAGE / "pixel-diff-audit.json"


def _pixels(path: Path) -> tuple[int, int, int, bytes]:
    data = path.read_bytes()
    position = 8
    idat: list[bytes] = []
    width = height = bit_depth = color_type = interlace = -1
    while position < len(data):
        length = struct.unpack_from(">I", data, position)[0]
        chunk_type = data[position + 4 : position + 8]
        chunk = data[position + 8 : position + 8 + length]
        position += length + 12
        if chunk_type == b"IHDR":
            width, height, bit_depth, color_type, _, _, interlace = struct.unpack(
                ">IIBBBBB", chunk
            )
        elif chunk_type == b"IDAT":
            idat.append(chunk)
        elif chunk_type == b"IEND":
            break

    if bit_depth != 8 or color_type not in (2, 6) or interlace != 0:
        raise ValueError(
            f"unsupported PNG layout in {path}: depth={bit_depth}, "
            f"color_type={color_type}, interlace={interlace}"
        )

    bytes_per_pixel = 4 if color_type == 6 else 3
    stride = width * bytes_per_pixel
    raw = zlib.decompress(b"".join(idat))
    decoded = bytearray(height * stride)
    previous = bytearray(stride)
    offset = 0
    for y in range(height):
        filter_type = raw[offset]
        offset += 1
        row = bytearray(raw[offset : offset + stride])
        offset += stride
        for index in range(stride):
            left = row[index - bytes_per_pixel] if index >= bytes_per_pixel else 0
            above = previous[index]
            upper_left = (
                previous[index - bytes_per_pixel]
                if index >= bytes_per_pixel
                else 0
            )
            if filter_type == 1:
                row[index] = (row[index] + left) & 0xFF
            elif filter_type == 2:
                row[index] = (row[index] + above) & 0xFF
            elif filter_type == 3:
                row[index] = (row[index] + ((left + above) // 2)) & 0xFF
            elif filter_type == 4:
                predictor = left + above - upper_left
                distances = (
                    abs(predictor - left),
                    abs(predictor - above),
                    abs(predictor - upper_left),
                )
                nearest = (
                    left
                    if distances[0] <= distances[1]
                    and distances[0] <= distances[2]
                    else above
                    if distances[1] <= distances[2]
                    else upper_left
                )
                row[index] = (row[index] + nearest) & 0xFF
            elif filter_type != 0:
                raise ValueError(f"unsupported PNG filter {filter_type} in {path}")
        decoded[y * stride : (y + 1) * stride] = row
        previous = row
    return width, height, bytes_per_pixel, bytes(decoded)


def _diff(c54_path: Path, c58_path: Path) -> dict[str, Any]:
    width, height, bpp, left = _pixels(c54_path)
    width2, height2, bpp2, right = _pixels(c58_path)
    if (width, height, bpp) != (width2, height2, bpp2):
        raise ValueError(f"image geometry differs: {c54_path.name}")

    rows: list[tuple[int, int, int]] = []
    pixel_count = 0
    x_min, x_max = width, -1
    y_min, y_max = height, -1
    stride = width * bpp
    for y in range(height):
        row_start = y * stride
        min_x, max_x = width, -1
        for x in range(width):
            offset = row_start + x * bpp
            if left[offset : offset + bpp] != right[offset : offset + bpp]:
                min_x = min(min_x, x)
                max_x = max(max_x, x)
                pixel_count += 1
        if max_x >= 0:
            rows.append((y, min_x, max_x))
            x_min = min(x_min, min_x)
            x_max = max(x_max, max_x)
            y_min = min(y_min, y)
            y_max = max(y_max, y)

    bands: list[list[int]] = []
    for y, min_x, max_x in rows:
        if not bands or y > bands[-1][1] + 1:
            bands.append([y, y, min_x, max_x])
        else:
            bands[-1][1] = y
            bands[-1][2] = min(bands[-1][2], min_x)
            bands[-1][3] = max(bands[-1][3], max_x)

    return {
        "width": width,
        "height": height,
        "changed_pixel_count": pixel_count,
        "changed_pixel_bbox": None
        if pixel_count == 0
        else {"x_min": x_min, "y_min": y_min, "x_max": x_max, "y_max": y_max},
        "changed_row_bands": bands,
    }


def main() -> None:
    comparison = json.loads(COMPARISON.read_text(encoding="utf-8"))
    names = sorted(
        set(comparison["path_sensitive_differences"])
        | set(comparison["localized_korean_next_images"])
    )
    records = []
    for name in names:
        image = next(record for record in comparison["images"] if record["file"] == name)
        records.append(
            {
                "file": name,
                "class": "localized_korean_next"
                if name in comparison["localized_korean_next_images"]
                else "nonlocalized_path_sensitive",
                **_diff(C54_ROOT / name, C58_ROOT / name),
            }
        )

    result = {
        "task_id": comparison["task_id"],
        "method": (
            "Exact per-pixel RGBA/RGB comparison after PNG decompression and "
            "filter reversal; raw images remain unchanged. Row bands describe "
            "where C54 and C58 pixel values differ."
        ),
        "nonlocalized_pair_count": sum(
            record["class"] == "nonlocalized_path_sensitive" for record in records
        ),
        "localized_korean_pair_count": sum(
            record["class"] == "localized_korean_next" for record in records
        ),
        "images": records,
    }
    OUTPUT.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(
        f"Pixel-compared {len(records)} changed images: "
        f"nonlocalized={result['nonlocalized_pair_count']}, "
        f"localized Korean Next={result['localized_korean_pair_count']}"
    )


if __name__ == "__main__":
    main()
