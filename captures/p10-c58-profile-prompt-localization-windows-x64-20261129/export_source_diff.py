from __future__ import annotations

import subprocess
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
OUTPUT = Path(__file__).resolve().parent / "source.diff"
PATHS = (
    "cmake/tests/next.cmake",
    "docs/qt-rewrite/phase-4-resource-inventory.json",
    "docs/qt-rewrite/phase-4-resource-inventory.md",
    "resources/assets/translations/ClassMngr_ko_KR.ts",
    "scripts/phase4/generate_resource_inventory.py",
    "src/next/application/interrupted_workspace_recovery_flow.h",
    "src/next/application/normal_workspace_creation_flow.h",
    "src/next/application/user_prompt_port.h",
    "src/next/bootstrap/application_bootstrap.cpp",
    "src/next/ui/qt_user_prompt_presenter.cpp",
    "tests/next/application_bootstrap_tests.cpp",
    "tests/next/qt_user_prompt_presenter_tests.cpp",
    "tests/next/unsaved_changes_resolution_flow_tests.cpp",
)

result = subprocess.run(
    ["git", "diff", "--binary", "--", *PATHS],
    cwd=ROOT,
    check=True,
    capture_output=True,
)
OUTPUT.write_bytes(result.stdout)
print(f"wrote {OUTPUT.relative_to(ROOT)} ({len(result.stdout)} bytes)")
