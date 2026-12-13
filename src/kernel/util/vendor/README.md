# Vendor

This directory contains third-party code used by this project.

The code contained here is maintained by its respective authors and is included in this repository for convenience and development purposes.

## Contents

| Directory | Source | Description |
|---|---|---|
| `printf/` | [mpaland/printf](https://github.com/mpaland/printf) | Tiny, fast, thread-safe, non-dependent and fully loaded printf implementation for embedded systems. |

## Licensing

Each vendored component retains its original license and copyright notices.

Refer to the respective component's license file for licensing terms.

## Modifications

Any modifications made to vendored code should be documented and kept distinguishable from the original source whenever practical.

printf: Removed test/ and .github/ because they aren't needed.
        Changed '#include "printf.h"' to '#include <stdio.h>'
