#include <stdio.h>

#include <wolfssl/options.h>
#include <wolfssl/wolfcrypt/sha256.h>

#define BUFFER_SIZE 1024

int main()
{
    byte shaSum[SHA256_DIGEST_SIZE];
    byte buffer[BUFFER_SIZE];   
    int i;   
    
    /*fill buffer with data to hash*/
    for(i = 0; i < BUFFER_SIZE; i++)
        buffer[i] = i;

    Sha256 sha;
    wc_InitSha256(&sha);
    wc_Sha256Update(&sha, buffer, sizeof(buffer));
    wc_Sha256Final(&sha, shaSum);

    printf("Hash SHA256:\n");

    for(i = 0; i < SHA256_DIGEST_SIZE; i++)
        printf("[%02d] - %d\n", i, shaSum[i]);
}
