#include <string.h>

#include "receive.h"

uint8_t signature[] = 
{
    7, 226, 220, 57, 157, 158, 118, 208, 181, 125, 
    163, 29, 149, 230, 50, 44, 214, 56, 249, 60, 
    98, 224, 217, 185, 69, 105, 27, 223, 81, 72, 
    142, 79, 179, 166, 108, 107, 248, 248, 137, 29, 
    108, 237, 68, 32, 196, 224, 195, 145, 172, 164, 
    134, 113, 156, 136, 191, 137, 25, 255, 30, 73, 
    23, 215, 31, 54, 
};

int receiveExtraData(uint8_t* extraData, size_t extraDataLen)
{
    if(extraDataLen < sizeof(signature))
        return sizeof(signature) - extraDataLen;
        
    memcpy(extraData, signature, sizeof(signature));
    return sizeof(signature);
}
