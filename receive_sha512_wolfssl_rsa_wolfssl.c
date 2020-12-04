#include <string.h>

#include "receive.h"

uint8_t signature[] = 
{
    107, 186, 97, 19, 15, 167, 234, 188, 80, 249,
    1, 247, 27, 11, 49, 3, 216, 43, 126, 111, 
    70, 79, 106, 129, 195, 152, 136, 77, 192, 105, 
    0, 120, 76, 77, 246, 222, 206, 148, 31, 166, 
    26, 16, 172, 158, 44, 41, 223, 204, 229, 217, 
    250, 148, 228, 164, 186, 200, 60, 199, 79, 71, 
    53, 174, 157, 36, 74, 144, 98, 182, 252, 203, 
    163, 57, 88, 143, 104, 207, 8, 135, 82, 164, 
    139, 222, 90, 202, 36, 77, 247, 92, 153, 249, 
    250, 170, 179, 39, 122, 235, 163, 18, 38, 173, 
    205, 32, 210, 155, 225, 224, 138, 103, 231, 26, 
    160, 63, 204, 50, 12, 104, 47, 8, 234, 57, 
    37, 125, 75, 249, 68, 68, 113, 136,
};

int receiveExtraData(uint8_t* extraData, size_t extraDataLen)
{
    if(extraDataLen < sizeof(signature))
        return sizeof(signature) - extraDataLen;
        
    memcpy(extraData, signature, sizeof(signature));
    return sizeof(signature);
}
