#include "data.h"
#include "hash.h"
#include "sign.h"
#include "receive.h"

#define DATA_SIZE 256
#define EXTRA_DATA_SIZE 32
#define HASH_SIZE   32

int main()
{
    uint8_t data[DATA_SIZE];
    int dataLen = receiveData(data, DATA_SIZE);

    uint8_t extraData[EXTRA_DATA_SIZE];
    int extraDataLen = receiveExtraData(extraData, EXTRA_DATA_SIZE);

    uint8_t calculatedHash[HASH_SIZE];
    int calculatedHashLen = calcHash(data, dataLen, calculatedHash, HASH_SIZE);

#ifdef SIGN_DATA
    uint8_t receivedHash[HASH_SIZE];
    int receivedHashLen = checkSignature(extraData, extraDataLen, receivedHash, HASH_SIZE);
#else
    uint8_t* receivedHash = extraData;
    int receivedHashLen = extraDataLen;
#endif

    if(receivedHashLen != calculatedHashLen)
        return 1;

    int i;
    for(i=0; i < hashSize; i++)
        if(receivedHashBuffer[i] != calculatedHashBuffer[i])
            return 1;

    processData(data, dataLen);

    return 0;
}