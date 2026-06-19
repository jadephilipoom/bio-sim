#! /bin/bash

set -e
set -x

MODULE=$1
riscv32-unknown-elf-as $MODULE/$MODULE.s -o $MODULE/$MODULE.o
riscv32-unknown-elf-objdump -d $MODULE/$MODULE.o > $MODULE/$MODULE.dis
riscv32-unknown-elf-objcopy -O binary $MODULE/$MODULE.o $MODULE/$MODULE.bin
