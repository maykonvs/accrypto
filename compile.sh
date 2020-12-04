#!/bin/bash

HASHS=('sha256_wolfssl' 'sha512_wolfssl' 'sha3_256_wolfssl' 'sha3_512_wolfssl')
SIGNS=('rsa_wolfssl' 'ecc_secp256k1_wolfssl')

COMPILER='arm-linux-gnueabihf-gcc'

COMPILER_FLAGS='--static'

LINKER_DEFINES='-DPRINT'
HASH_LINKER_DEFINES=''
SIGN_LINKER_DEFINES='-DSIGN_DATA'

LINKER_FLAGS='-lwolfssl'
HASH_LINKER_FLAGS=''
SIGN_LINKER_FLAGS='-lm -lpthread'

OUTPUT_FOLDER='executables'

# Verificando se existe a pasta de saída, se não cria ela.
if [ ! -d "$OUTPUT_FOLDER" ]; then
  mkdir $OUTPUT_FOLDER
fi

# Compilando os testes somente com hash (sem assinatura)
for I in ${HASHS[*]}; 
do 
    $COMPILER $COMPILER_FLAGS test_sender.c data_protobuf.c hash_${I}.c send_mock.c print.c $LINKER_DEFINES $HASH_LINKER_DEFINES $LINKER_FLAGS $HASH_LINKER_FLAGS -o $OUTPUT_FOLDER/test_sender_${I}.out
    $COMPILER $COMPILER_FLAGS test_receiver.c receive_protobuf.c receive_${I}.c hash_${I}.c data_protobuf.c print.c $LINKER_DEFINES $HASH_LINKER_DEFINES $LINKER_FLAGS $HASH_LINKER_FLAGS -o $OUTPUT_FOLDER/test_receiver_${I}.out
done;

# Compilando os testes com hash e assinatura
for I in ${HASHS[*]}; 
do 
    for J in ${SIGNS[*]}; 
    do 
        $COMPILER $COMPILER_FLAGS test_sender.c data_protobuf.c hash_${I}.c sign_${J}.c send_mock.c print.c $LINKER_DEFINES $SIGN_LINKER_DEFINES $LINKER_FLAGS $SIGN_LINKER_FLAGS -o $OUTPUT_FOLDER/test_sender_${I}_${J}.out
        $COMPILER $COMPILER_FLAGS test_receiver.c receive_protobuf.c receive_${I}_${J}.c hash_${I}.c sign_${J}.c data_protobuf.c print.c $LINKER_DEFINES $SIGN_LINKER_DEFINES $LINKER_FLAGS $SIGN_LINKER_FLAGS -o $OUTPUT_FOLDER/test_receiver_${I}_${J}.out
    done;
done;

# arm-linux-gnueabihf-gcc --static test_sender.c data_protobuf.c hash_sha3_512_wolfssl.c sign_ecc_secp256k1_wolfssl.c send_mock.c print.c -DSIGN_DATA -DPRINT -lwolfssl -lm -lpthread -o test_sender.out
# arm-linux-gnueabihf-gcc --static test_receiver.c receive_protobuf.c receive_sha3_512_ecc_secp256k1.c data_protobuf.c hash_sha3_512_wolfssl.c sign_ecc_secp256k1_wolfssl.c print.c -DSIGN_DATA -DPRINT -lwolfssl -lm -lpthread -o test_receiver.out