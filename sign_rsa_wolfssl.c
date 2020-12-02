#include <wolfssl/options.h>
#include <wolfssl/wolfcrypt/rsa.h>

#include "sign.h"
#include "keys.h"

const int signatureSize;

int sign(uint8_t* hash, size_t hashLen, uint8_t* out, size_t outLen)
{
    RsaKey key;
    int32_t idx = 0;

    RNG rng;
    wc_InitRng(&rng);

    wc_InitRsaKey(&key, NULL);
    wc_RsaSetRNG(&key, &rng);
    wc_RsaPrivateKeyDecode(rsa_private_key, &idx, &key, sizeof(rsa_private_key));

    int len = wc_RsaSSL_Sign(hash, hashLen, out, outLen, &key, &rng);

    wc_FreeRsaKey(&key);
    wc_FreeRng(&rng);

    return len;
}

int checkSignature(uint8_t* signature, size_t signatureLen, uint8_t* out, size_t outLen)
{
    // Encriptando
    RsaKey key;
    int32_t idx = 0;
    
    wc_InitRsaKey(&key, NULL);
    wc_RsaPublicKeyDecode(rsa_public_key, &idx, &key, sizeof(rsa_public_key));
    
    int len = wc_RsaSSL_Verify(signature, signatureLen, out, outLen, &key);

    wc_FreeRsaKey(&key);

    return len;
}
