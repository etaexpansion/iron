# Development

## Getting Started

Run `.bin/setup` once to download `bazel` and `buildifier`. The C toolchain is
[hermetic-llvm](https://github.com/hermeticbuild/hermetic-llvm), so no system
compiler or SDK is needed.

On Windows, run `.bin/setup` from Git Bash. Git Bash rewrites arguments that
look like Unix paths, including Bazel labels such as `//...`, so either set
`MSYS_NO_PATHCONV=1` there or run `.bin\bazel` from PowerShell or `cmd`.

## Portability

All C in this repository is ISO C99. The build passes
`-std=c99 -Wall -Wextra -Wpedantic -Werror` to every `.c` file, so language
extensions and features from later standards fail to compile.

Anything specific to one compiler or platform goes behind `#if` or `#ifdef`
with a fallback for everything else, as `TEST_PRINTF_FORMAT` does in
[`clib/testing/test.h`](../clib/testing/test.h).

[GitHub Actions](../.github/workflows/test.yml) runs `.bin/bazel test //...` on
Linux x86_64, macOS ARM64, and Windows x86_64 for every pull request and every
push to `main`. It also checks each `.c` file with
`gcc -std=c99 -pedantic-errors`, because Clang quietly accepts a few constructs
that C99 does not, such as a compound literal initializing static data.

## Testing

Use:

```sh
.bin/bazel test //...
.bin/coverage
```

Tests use the small in-house library in
[`clib/testing/`](../clib/testing/test.h): write each test as a function, check
it with `EXPECT` and `ASSERT`, list the tests in `TEST_MAIN`, and depend on
`//clib/testing` from a `cc_test`.

`.bin/coverage` runs the tests with LLVM source-based coverage, prints an
`llvm-cov` summary, and writes an HTML report and `lcov.info` to `coverage/`.
It fails unless every region, function, line, and branch is covered, and
unless every non-test `.c` file is exercised by at least one test.

## Editor

The repository ships VS Code settings in [`.vscode/`](../.vscode). Install the
recommended extensions when prompted. The integrated terminal puts `.bin/` on
`PATH`, so `bazel` there is the pinned one.

Code intelligence comes from `clangd`, launched through `.bin/clangd`, which
uses the same hermetic LLVM as the build and regenerates `compile_commands.json`
from Bazel each time it starts. After changing a `BUILD.bazel` file, run
**clangd: Restart language server** (or `.bin/compile-commands`) to pick up the
new targets.

**Debug current file's target** builds the target named after the open file
(for example `//clib/str:str_test` from `clib/str/str_test.c`) with
`--compilation_mode=dbg` and launches it under LLDB. After `.bin/coverage`,
**Coverage Gutters: Display Coverage** shows `coverage/lcov.info` inline.
