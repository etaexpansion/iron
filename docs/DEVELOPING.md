# Development

## Getting Started

Run `.bin/setup` once to download `bazel`. The C toolchain is
[hermetic-llvm](https://github.com/hermeticbuild/hermetic-llvm), so no system
compiler or SDK is needed.

## Testing

Use:

```sh
.bin/bazel test //...
.bin/coverage
```

Tests use the small in-house library in [`testing/`](testing/test.h): write
each test as a function, check it with `EXPECT` and `ASSERT`, list the tests in
`TEST_MAIN`, and depend on `//testing` from a `cc_test`.

`.bin/coverage` runs the tests with LLVM source-based coverage, prints an
`llvm-cov` summary, and writes an HTML report and `lcov.info` to `coverage/`.
It fails unless every region, function, line, and branch is covered, and
unless every non-test `.c` file is exercised by at least one test.