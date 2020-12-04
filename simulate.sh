#!/bin/bash

GEM5_FOLDER='../gem5'
GEM5_SIM=${GEM5_FOLDER}/build/ARM/gem5.opt
GEM5_SYSTEM=${GEM5_FOLDER}/configs/example/arm/starter_se.py
GEM5_CPU='minor'

BENCHMARKS_FOLDER='benchmarks'

OUTPUTS_FOLDER='executables'
OUTPUTS=$(find $executables -type f -name "test_sender_sha256_wolfssl.out")

for entry in ${OUTPUTS[*]}; 
do
    NAME=$(basename -s .out ${entry})
    $GEM5_SIM -d $BENCHMARKS_FOLDER/$NAME $GEM5_SYSTEM --cpu="${GEM5_CPU}" $entry
done

# ../gem5/build/ARM/gem5.opt ../gem5/configs/example/arm/starter_se.py --cpu="minor" test_receiver_sha256_wolfssl_ecc_secp256k1_wolfssl.out