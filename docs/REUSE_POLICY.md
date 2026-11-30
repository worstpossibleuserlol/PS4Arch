# Third-party reuse and licensing policy

PS4Arch integrates community projects, so every imported component must have a traceable source and a clear permission basis.

## PS4Arch's own license

Original PS4Arch code and documentation are released under the MIT License in the repository-root `LICENSE` file.

That grant applies only to material authored for PS4Arch. It does not relicense third-party kernels, drivers, firmware, payloads, package sources, images, fonts, logos, or other assets. Those remain under their own licenses and copyright terms.

## Rules before importing code or assets

1. Confirm the exact repository, branch/commit, and files to be reused.
2. Locate the license that applies to those files. A public GitHub repository or a Fork button is not, by itself, a license.
3. Preserve copyright notices, license text, attribution, and modification notices required by the license.
4. Record the upstream URL, commit, local path, license/SPDX identifier, and any local modifications in the third-party register.
5. Review package recipes, patches, firmware blobs, images, fonts, logos, and downloaded binaries separately. A repository's top-level license does not automatically clear every asset or dependency.
6. For GPL-covered code, satisfy the applicable source-code and redistribution requirements when conveying binaries or modified versions. Do not mix incompatible terms.
7. If no applicable license is found, do not copy, modify, or redistribute the work without permission from the rights holder.
8. Prefer a clean adapter around an upstream tool over copying the upstream project into PS4Arch.

## Current findings

- X-F1REBALL-X/PS4-Linux: root LICENSE inspected; GNU GPL version 3.
- meerzulee/linux-psx: root LICENSE inspected; GNU GPL version 2.
- Several other shortlisted repositories had no root-level LICENSE file on the checked ref. They remain reference-only pending an audit of notices and explicit permission.
- No third-party source repositories or binary artifacts are bundled merely because their GitHub pages are public.
- The TypeScript binding depends on the npm package `koffi` version `3.3.8`. Its MIT license was inspected in the upstream `LICENSE.txt`; the dependency is installed by npm and is not vendored into PS4Arch. The upstream README identifies its source monorepository separately, so PS4Arch records the package version rather than claiming an audited source commit.

This document is an engineering checklist, not legal advice.
