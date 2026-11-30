#!/usr/bin/env python3
"""Validate the PS4Arch upstream metadata without network access."""

from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MANIFEST = ROOT / "config" / "upstreams.json"
ALLOWED_LICENSE_STATES = {
    "root-license-verified",
    "root-license-not-found-on-checked-ref",
    "not-audited",
}


def main() -> int:
    try:
        data = json.loads(MANIFEST.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        print(f"ERROR: cannot read {MANIFEST}: {exc}", file=sys.stderr)
        return 2

    errors: list[str] = []
    sources = data.get("sources")
    if not isinstance(sources, list) or not sources:
        errors.append("'sources' must be a non-empty array")
        sources = []

    seen: set[str] = set()
    for index, source in enumerate(sources):
        label = f"sources[{index}]"
        if not isinstance(source, dict):
            errors.append(f"{label} must be an object")
            continue
        source_id = source.get("id")
        if not isinstance(source_id, str) or not source_id:
            errors.append(f"{label}.id must be a non-empty string")
        elif source_id in seen:
            errors.append(f"duplicate source id: {source_id}")
        else:
            seen.add(source_id)

        repository = source.get("repository")
        if not isinstance(repository, str) or repository.count("/") != 1:
            errors.append(f"{label}.repository must use owner/name form")

        if not isinstance(source.get("ref"), str) or not source["ref"]:
            errors.append(f"{label}.ref must be a non-empty string")

        license_info = source.get("license")
        if not isinstance(license_info, dict):
            errors.append(f"{label}.license must be an object")
        elif license_info.get("status") not in ALLOWED_LICENSE_STATES:
            errors.append(f"{label}.license.status is not recognized")

        integration = str(source.get("integration", ""))
        allowed_integration = (
            integration == "reference-only"
            or integration.startswith("blocked-")
            or integration.startswith("research-only")
            or integration.startswith("download-only-")
        )
        if not allowed_integration:
            errors.append(
                f"{label} uses an integration state that needs a defined review gate"
            )

    rejected = data.get("rejected_or_unresolved_paths", [])
    if not isinstance(rejected, list):
        errors.append("'rejected_or_unresolved_paths' must be an array")

    if errors:
        for error in errors:
            print(f"ERROR: {error}", file=sys.stderr)
        return 1

    print(f"Validated {len(sources)} upstream records.")
    print(f"Recorded {len(rejected)} rejected/unresolved repository paths.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
