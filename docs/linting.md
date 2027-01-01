# Suggestions from clang-tidy

`./sc4 lint <file.cpp> ...` runs [clang-tidy](https://clang.llvm.org/extra/clang-tidy/) on sources as a helper for the
[source-writing checklist](structural-review.md#writing-good-source). It is optional. **A finding is a suggestion, not a fault**: nothing is gated
on it, it is not part of the structural review, and it is never applied automatically (the wrapper refuses `--fix`).

## Set up (once)

From the repository root, after `./sc4 setup` and with Docker running:

    .local\uv\uv.exe pip install --python venv\Scripts\python.exe clang-tidy     # the PyPI wheel, tried with 23.1.8
    ./sc4 lint --setup                                                           # headers from the build image to .local/lint/

The copied headers are Microsoft's: they stay in `.local/` and are never committed. The wheel needs the Microsoft C++ runtime
(`msvcp140.dll`). Where none is installed, the wrapper uses the copy that Windows keeps for Edge WebView.
`SC4_CLANG_TIDY` names another clang-tidy program.

## Use

    ./sc4 lint reconstruction/src/o1/<Class>/<file>.cpp
    ./sc4 lint --all <file>       # adds bugprone-* and every magic number: mostly noise
    ./sc4 lint --json <file>

The checks are in `tools/lint.yaml`: C-style casts, missing `const` (locals, member functions, pointer parameters) and magic numbers. The wrapper
reports a number only when it is written in hex with four digits or more: ids, flags and file tags. Smaller ones with a meaning are still yours to
find.

## The bytes still decide

The linter knows nothing about the match. After any edit: `./sc4 check` for a file you submit, `./sc4 struct check` for integrated sources.

| Suggestion | Before you take it |
|---|---|
| `static_cast` or `reinterpret_cast` for `(T*)x` | Same object in the trial. Often the better fix is a real type that needs no cast |
| `const` on a local | Same object in the trial. Skip it on lock holders and other objects that are there for their destructor |
| name for a number | Same object with a `const int` at namespace scope. Only when the meaning is known |
| `const` on a member function or pointer parameter | Changes the linker name: every declaration must change with it ([checklist](structural-review.md#writing-good-source)) |

## What the trial showed (January 2027)

- clang-tidy reads the sources only as **GNU driver with `-std=c++98`** and `-Wno-invalid-token-paste`: 100 of 100 files parsed, mostly in under a second.
  The `cl` driver mode starts at C++14 and parsed 26 of 50.
- Precision, judged from the lines by the author of the wrapper (a small sample): 16 of 20 findings of the default checks were right. The wrong ones were
  numbers (bit masks, a padding size) and a `const` lock holder.
- `bugprone-*`: none of 16 sampled findings was worth an edit. Most point at what the original does.
- cppcheck was not tried: it has no official wheel on PyPI.

Clang is not cl 13.10: a file that parses can still be read differently, and a source that only MSVC accepts is reported as `NOT PARSED`.
