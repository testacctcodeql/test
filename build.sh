#!/bin/bash -eu
cd $SRC/conti_test

# Set default values for AR and RANLIB if not set
export AR=${AR:-ar}
export RANLIB=${RANLIB:-ranlib}

# Build the library
make clean
make -j$(nproc) CC="$CC" CFLAGS="$CFLAGS" AR="$AR" RANLIB="$RANLIB"

# Compile the fuzzer
$CC $CFLAGS -I./include \
    fuzzer.c \
    src/intlist.c \
    src/stats.c \
    $LIB_FUZZING_ENGINE \
    -o $OUT/conti_test_fuzzer
