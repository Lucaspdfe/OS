# copy OVMF_VARS to current directory (qemu modifies this)
cp /usr/share/edk2-ovmf/x64/OVMF_VARS.4m.fd .

qemu-system-x86_64 \
    -machine q35 \
    -cpu max \
    -m 512M \
    -serial stdio \
    -drive if=pflash,format=raw,unit=0,file=/usr/share/edk2-ovmf/x64/OVMF_CODE.4m.fd,readonly=on \
    -drive if=pflash,format=raw,unit=1,file=OVMF_VARS.4m.fd \
    -drive format=raw,file=build/img.raw \
    -net none
