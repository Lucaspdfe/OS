OMVF_VARS_orig=/usr/share/edk2-ovmf/x64/OVMF_VARS.4m.fd
OVMF_VARS=./OVMF_VARS.4m.fd
OVMF_CODE=/usr/share/edk2-ovmf/x64/OVMF_CODE.4m.fd

# copy OVMF_VARS to current directory (qemu modifies this)
cp $OMVF_VARS_orig $OVMF_VARS

qemu-system-x86_64 \
    -machine q35 \
    -cpu max \
    -m 512M \
    -serial stdio \
    -drive if=pflash,format=raw,unit=0,file=$OVMF_CODE,readonly=on \
    -drive if=pflash,format=raw,unit=1,file=$OVMF_VARS \
    -drive format=raw,file=build/img.raw \
    -net none
