#!/bin/sh
set -e

make_sig() {
    printf '\312\376\272\276\000\001'
}

rm -rf testdata
mkdir -p testdata/sub

printf 'Hello, world!\n' > testdata/clean.txt
head -c 10000 /dev/urandom > testdata/random.bin
: > testdata/empty.bin
printf '\312\376\272\276\000' > testdata/partial.bin
make_sig > testdata/exact.bin
{
    head -c 5000 /dev/zero
    make_sig
    head -c 100 /dev/zero
} > testdata/infected.bin
{
    printf 'xx\312\376'
    make_sig
} > testdata/tricky.bin
make_sig > testdata/noaccess.bin
chmod 000 testdata/noaccess.bin
make_sig > testdata/sub/hidden.bin

printf '%s\n' 'Test data created in ./testdata'
