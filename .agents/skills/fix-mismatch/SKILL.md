---
name: fix-mismatch
description: Fix a decompiled function that is logically equivalent but does not match the original, e.g. register allocation or instruction selection differences. Use when asked to fix a mismatch, regalloc issue, or non-matching (m/M) function.
---

# Fix a mismatching function

Edit the C++ source in the tree, then build and check until the function matches.
Follow the code style rules in `AGENTS.md`. Run all commands from the repo root.

## Build and check

```bash
ninja -C build && tools/check <function> --always-diff --no-pager --format=plain
```

- Always build first. `tools/check` compares the last linked ELF and does not rebuild it.
- `--no-pager --format=plain` is needed for non-interactive use.
- `<function>` must be the mangled name of the function or a substring of the name that
  uniquely identifies the function. When running non-interactively, it will error if the name
  is ambiguous.
- For long functions, add `-U3` to collapse matching lines, or `-V3` to also collapse lines that
  only differ in registers. There must be no space before the number.
- Builds share the same output, so test one variant at a time.

## Read the output

- `OK` means the function matches. `mismatch` is followed by the first differing address.
- `TARGET` is the original and `CURRENT (N)` is our build. `N` is the diff score: lower is
  closer, and 0 is a match.
- Markers between the columns:
  - `r`: only registers differ
  - `s`: only stack offsets differ
  - `|`: different instruction
  - `<` / `>`: instruction only in the original / only in our build
- Unmarked lines are equal, even if the addresses of globals or call targets look different.

## Find functions and symbols

- `data/uking_functions.csv` lists every function as `Address,Quality,Size,Name`. Quality is
  `O` (matching), `m` (non-matching, minor), `M` (non-matching, major), `W` (WIP),
  `U` (not decompiled) or `L` (library).
- `tools/listsym -l <substring>` lists symbols in our build with their mangled names. Without
  `-l`, functions already marked as decompiled in the CSV are hidden.

## Finding a match

This is mostly a Free-for-all. Be creative, try many different ways to write the same code.
You are also free to change other parts of the code (library functions used by the current function,
headers, function signatures, other inlined helpers, etc) for exploring a match.

You are also allowed to change the signature of the current function, since almost all of the function
signatures are guesses (the original binary is stripped). When multiple signature matches,
choose one that satisfies the coding style more and with fewer hacks. If it cannot be decided,
keep the current signature unless changing it is required to produce a match.

You should also analyze the LLVM IR (see below), but do not get carried away writing code to
satisfy some LLVM internal condition, or you might miss some bigger change that
produces a better match overall.

## Analyzing LLVM IR

Use the LLVM IR dump tool to analyze why the assembly changed (or did not change).
`--passes` print the IR after each optimization pass rather than only the final
optimized IR.

```bash
tools/irdump <function> --passes [-o OUTPUT]
```

Just like the check tool, `<function>` must be the mangled name or uniquely identifies the function.

When trying several scratch source files at once, you can specify additional arguments:
```bash
tools/irdump <function> --passes --source-file SOURCE --compdb-file COMPDB_FILE_KEY [-o OUTPUT]
```

This will compile `SOURCE`, but use `COMPDB_FILE_KEY` to derive the commands to pass to the compiler.

`-o OUTPUT` writes the output to a file. By default it writes the output to stdout.

Only report a concise version of the IR analysis: small IR or pseudo-IR snippets for each variant,
the pass by name, and only as much Clang/LLVM detail as the explanation needs. Say which steps were
read from the dumps and which come from knowledge of LLVM. Also mention if the IR analysis did not
help fixing the mismatch.

## Analyze the result for hacks

After finding a match, always ask whether a developer would have written it in the same way originally.

Some warning signs:
- Bypassing an accessor/helper that the surrounding code uses
- Casts/temporaries with no purpose.
- Inline asm (including `asm("")`), and `volatile`
- One access written differently from its neighbours
- Barrier or `__builtin_assume`
- Dead reads

A warning sign is a question to settle and not necessarily a hack. It's only a hack when it's not
something that would normally be written by a developer for production code (e.g. `asm("")`, `__builtin_*` functions),
whereas inconsistent styles and usage of helpers can be attributed to human error.

**Find the root cause of every codegen difference you fix.**

"This form matches" is not a finished answer. Before handing back, be able to say why the old source cannot
give the target's code and why the new one does: which construct differs in the IR, which pass makes the two diverge,
why later passes do not bring them back together, and how that becomes the instructions that differed, etc.
Trace it with the LLVM IR pass dumps.

When multiple forms match, keep the most readable form according to modern coding guidelines.


## Finish

1. `tools/check` updates the quality in `data/uking_functions.csv` by itself (e.g. `m` to `O`).
   Review it with `git diff`, and keep it with the source change.
2. Rebuild with `ninja -C build` and run `tools/check` without a function
   to check everything for regressions.
3. If nothing matches, restore the original code.
4. Report what fixed it and which cleaner patterns did not match.

Do not use `tools/decompme` unless asked, since it uploads the function to decomp.me.
Run with `--no-confirm` to skip the interactive confirmation when asked to upload a mismatch.
