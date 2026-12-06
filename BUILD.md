# How to build

## Dependencies

First of all, you will need a Linux Distro (you can use WSL for windows or homebrew on MacOS, but you're on your own!).

All dependencies are listed below:
 - make
 - gcc
 - nasm
 - binutils (for `ld`)
 - mtools (for `mmd` and `mcopy`)
 - dosfstools (for `mkfs.fat`)

Optional:
 - qemu-system-x86 (for `qemu-system-x86_64`, for running only)

## Commands

To build, simply run `make`.

## Output

After successfully building, the image will be on build/img.raw.

You can run that image with a VM (qemu-system-x86_64 or other) or on real hardware (not guaranteed).

## Troubleshooting

 - `command not found`: The required package is missing. Install the package listed in the Dependencies section.

More fixes will be added as new **Issues** are resolved.
