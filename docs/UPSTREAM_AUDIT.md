# Upstream repository audit

Reviewed on 2026-11-30 using the repositories and branches listed in `config/upstreams.json`. This is a source shortlist, not a statement that every project is safe to merge.

## Primary references

| Repository | Role | Finding / decision |
|---|---|---|
| [X-F1REBALL-X/PS4-Linux](https://github.com/X-F1REBALL-X/PS4-Linux) | Arch + KDE distribution image and integration reference | Root LICENSE is GPL-3.0. Its README marks CUH-10xx/Aeolia untested and its loader range is documented as 5.05–13.52. Reference only until exact artifacts and obligations are audited. |
| [meerzulee/linux-psx](https://github.com/meerzulee/linux-psx) | PS4 kernel patches/configs, matching modules, Mesa work and diagnostics | Root LICENSE is GPL-2.0. Its current PS4 status table reports Baikal B1 testing and Aeolia as untested. Best technical evidence source; do not describe it as Aeolia-ready. |
| [danyboy666/ps4-linux-12xx](https://github.com/danyboy666/ps4-linux-12xx) | Kernel fork and model-specific fixes | README lists some Aeolia models for a 6.15.4 candidate, but not an exact CUH-1000A + FW 14.00 pass. No root LICENSE was found on the checked branch; code reuse blocked pending permission. |
| [7coil/archlinux-on-ps4](https://github.com/7coil/archlinux-on-ps4) | Arch rootfs generation automation | Useful build-system reference. No root LICENSE was found on the checked branch; do not copy scripts until permission is clarified. |
| [Hakkuraifu/PS4Linux-Documentation](https://github.com/Hakkuraifu/PS4Linux-Documentation) | Historical model/kernel/install documentation | Useful historical index, but old kernel links and commands need revalidation. No root LICENSE was found on the checked branch. |
| [Hakkuraifu/PS4Linux-ArchDrivers](https://github.com/Hakkuraifu/PS4Linux-ArchDrivers) | Arch driver package recipes | Historical reference only: checked branch's latest commit is from 2022 and its README reports Mesa 22.0.3. No root LICENSE was found. |
| [DionKill/ps4-video-archlinux](https://github.com/DionKill/ps4-video-archlinux) | PS4-patched Arch graphics PKGBUILDs | Potentially useful for comparing patch packaging; no root LICENSE was found in the checked branch. Review source file notices and request permission before copying. |
| [rinsuki/ps4linux-video-drivers](https://github.com/rinsuki/ps4linux-video-drivers) | Earlier patched graphics package reference | Historical; no root LICENSE was found in the checked branch. Not selected as a binary source. |

## Secondary / model-specific research

- [rtyker/ps4-linux-baikal](https://github.com/rtyker/ps4-linux-baikal): Baikal-specific work; not a kernel choice for the user's Aeolia console.
- [Leosupergamer/ps4-linux](https://github.com/Leosupergamer/ps4-linux): additional kernel history; license and exact model coverage still require review.
- [himepro923/ps4-linux-12xx](https://github.com/himepro923/ps4-linux-12xx): kernel fork with branches explicitly described as experimental or model-specific; no root LICENSE found on the checked branch.
- [centi07/arch-ps4-aur](https://github.com/centi07/arch-ps4-aur): package recipe candidate; license and maintenance status still require review.
- [FalsePhilosopher/mesa-docker-ps4](https://github.com/FalsePhilosopher/mesa-docker-ps4): build-environment candidate; license and build reproducibility still require review.
- [orbis-ports/mesa-ps4](https://github.com/orbis-ports/mesa-ps4): repository exists, but the expected README path was not available on the checked ref; scope and license remain unverified.
- [orbis-ports/orbis-compat](https://github.com/orbis-ports/orbis-compat): compatibility research candidate; not established as a Linux kernel/driver dependency.

## Earlier references that did not resolve

The following exact repository paths returned GitHub 404 during this audit and are excluded from integration:

- `LeonCzech/ps4-linux-12xx`
- `meerzulee/linux-ps4`
- `ps4-linux/ps4-linux-loader`

Do not substitute a similarly named repository without verifying its owner, source, and license.

## Integration decision

Only metadata and links are included in PS4Arch for now. No complete upstream repository, binary payload, driver package, root filesystem image, artwork, or kernel source has been copied. The source registry records what should be evaluated next.


## Developer SDK dependency

| Repository / package | Role | Finding / decision |
|---|---|---|
| [Koromix/koffi](https://github.com/Koromix/koffi), npm package `koffi@3.3.8` | Node.js C foreign-function interface used by the TypeScript binding | MIT license inspected in upstream `LICENSE.txt`. The exact npm package version is pinned in `bindings/typescript/package.json`. Koffi source is not copied or vendored. Its supported host platforms do not prove PS4 Orbis compatibility. |

The other language bindings use their standard FFI mechanisms (`ctypes`, Rust's C ABI, `cgo`, and .NET P/Invoke) and add no third-party runtime dependencies.
