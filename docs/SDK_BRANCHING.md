# Language SDK branch layout

PS4Arch keeps one native C++ core and a shared C ABI, while providing language-specific host SDK bindings. To make language work independent and reviewable, the repository uses one long-lived development branch per supported language.

## Branches and folders

| Language | Development branch | Main folder / owned files |
| --- | --- | --- |
| C++ | `language/cpp` | `core/` and the native C++ tests in `tests/` |
| C | `language/c` | `bindings/c/`, `core/include/ps4arch/ps4arch_c.h`, `core/src/c_api.cpp`, and `tests/c_api_tests.c` |
| Python | `language/python` | `bindings/python/` |
| Rust | `language/rust` | `bindings/rust/` |
| Go | `language/go` | `bindings/go/` |
| C# | `language/csharp` | `bindings/csharp/` |
| TypeScript | `language/typescript` | `bindings/typescript/` |

The language folders are the source-of-truth locations for their examples, wrappers, language-specific tests, and package metadata. The C and C++ tracks share native ABI/core files, so changes that affect both must be coordinated.

## How the branches relate

- `main` is the stable default branch.
- `feature/multilanguage-sdk` is the SDK integration branch and the common starting point for the language branches.
- Each `language/*` branch is created from the same SDK integration baseline. This keeps the shared ABI and the other bindings available while a language-specific change is developed.
- A Git branch is a full repository snapshot, not a folder-only checkout. All seven branches initially contain the same complete SDK tree; the table above defines which folder each branch should normally change.
- Keep normal language-specific edits inside that language's owned folder and tests.
- Changes to the shared C ABI, C++ core behavior, CMake configuration, common CI, or shared API structs must be coordinated with the integration branch because they can affect every binding.
- Open a pull request from a language branch back into `feature/multilanguage-sdk`. Once the complete SDK change is reviewed and validated, the integration branch can be proposed for `main`.

These are development branches, not seven separate runtimes shipped in the PS4 application. All wrappers currently call the same host-side C ABI. This arrangement does not claim that the host shared library or language runtimes are supported by PS4 Orbis.

## Validation

Every language branch runs the complete shared CI suite on push, including the native C/C++ build, CTest, upstream-registry validation, and all binding tests. CodeQL also analyzes all configured languages on these branches. Running the full suite is intentional: it catches a change in one wrapper that accidentally breaks the common ABI or another language.

For local commands, use the [binding guide](../bindings/README.md). For ABI constraints and platform limits, see the [SDK design](MULTILANGUAGE_SDK.md).
