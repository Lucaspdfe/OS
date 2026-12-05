# Vendor

This directory contains third-party code used by this project.

The code contained here is maintained by its respective authors and is included in this repository for convenience and development purposes.

## Contents

| Directory | Source | Description |
|---|---|---|
| `uefi-headers/` | [kiznit/uefi-headers](https://github.com/kiznit/uefi-headers) | UEFI headers and definitions used by the bootloader. |

## Licensing

Each vendored component retains its original license and copyright notices.

Refer to the respective component's license file for licensing terms.

## Modifications

Any modifications made to vendored code should be documented and kept distinguishable from the original source whenever practical.

uefi-headers: Moved ProcessorBind.h from include/X64/ to include/ to resolve a header inclusion issue.