#include "data.h"
#include "hash.h"
#include "sign.h"
#include "send.h"

#define DATA_SIZE 256
#define HASH_SIZE   32
#ifdef SIGN_DATA
#define SIGNATURE_SIZE    32
#endif

int main()
{
    uint8_t data[DATA_SIZE];
    int dataLen = getData(data, DATA_SIZE);

    uint8_t hash[HASH_SIZE];
    int hashLen = calcHash(data, dataLen, hash, HASH_SIZE);

#ifdef SIGN_DATA
    uint8_t signatureBuffer[SIGNATURE_SIZE];
    int signatureLen = sign(hash, hashLen, signatureBuffer, SIGNATURE_SIZE);
    
    sendPkg(data, dataLen, signatureBuffer, signatureLen);
#else
    sendPkg(data, dataLen, hash, hashLen);
#endif

    return 0;
}