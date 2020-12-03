#include "data.h"
#include "errors.h"
#include "hash.h"
#include "send.h"
#include "sign.h"

#ifdef PRINT
#include <stdio.h>
#include "print.h"
#endif

#define DATA_SIZE 256
#define HASH_SIZE   256
#ifdef SIGN_DATA
#define SIGNATURE_SIZE    256
#endif

int main()
{
    uint8_t data[DATA_SIZE];
    int dataLen = getData(data, DATA_SIZE);

    if(dataLen < 0)
    {
        HANDLE_ERROR(ERROR_DATA, dataLen);
    }

#ifdef PRINT
    printBuffer("DATA", data, dataLen);
#endif

    uint8_t hash[HASH_SIZE];
    int hashLen = calcHash(data, dataLen, hash, HASH_SIZE);

    if(hashLen < 0)
    {
        HANDLE_ERROR(ERROR_HASH, hashLen);
    }

#ifdef PRINT
    printBuffer("HASH", hash, hashLen);
#endif

#ifdef SIGN_DATA
    uint8_t signature[SIGNATURE_SIZE];
    int signatureLen = sign(hash, hashLen, signature, SIGNATURE_SIZE);
    
    if(signatureLen < 0)
    {
        HANDLE_ERROR(ERROR_SIGNATURE, signatureLen);
    }

#ifdef PRINT
    printBuffer("SIGN", signature, signatureLen);
#endif

    sendPkg(data, dataLen, signature, signatureLen);
#else
    sendPkg(data, dataLen, hash, hashLen);
#endif

#ifdef PRINT
    printf("SUCESSO\n");
#endif

    return 0;
}