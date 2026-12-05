# Development

## Getting Started

Run `.bin/setup` once to download `bazel` and `buildifier`. The C toolchain is
[hermetic-llvm](https://github.com/hermeticbuild/hermetic-llvm), so no system
compiler or SDK is needed.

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
