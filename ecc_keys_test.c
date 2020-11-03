/*
 * Testa as chaves pública e privada do rsa encriptando uma mensagem com a chave pública e 
 * já desencriptando na sequencia com a chave privada, validando assim as mesmas.
 */

#include <stdio.h>

#include <wolfssl/options.h>
#include <wolfssl/wolfcrypt/asn_public.h>
#include <wolfssl/wolfcrypt/ecc.h>

#include "payload.h"
#include "ecc_keys.h"

#if defined(WOLFSSL_CUSTOM_CURVES) && defined(HAVE_ECC_KOBLITZ)

int main()
{
    // Encriptando
    ecc_key eccPublicKeySender, eccPublicKeyReceiver, eccPrivateKeySender, eccPrivateKeyReceiver;
    word32 idx = 0;
    
    int ret;
    ret = wc_ecc_init(&eccPrivateKeySender);
    ret |= wc_ecc_init(&eccPublicKeyReceiver);

    if(ret != 0)
    {
        printf("Inicialização das chaves de encriptacao falhou: %d\n", ret);
        return -1;
    }

    ret = wc_EccPrivateKeyDecode(ecc_private_key_sender, &idx, &eccPrivateKeySender, sizeof(ecc_private_key_sender));

    if(ret != 0)
    {
        printf("Erro decodificando as chaves de encriptacao 1: %d\n", ret);
        return -1;
    }

    ret = wc_EccPublicKeyDecode(ecc_public_key_receiver, &idx, &eccPublicKeyReceiver, sizeof(ecc_public_key_receiver));

    if(ret != 0)
    {
        printf("Erro decodificando as chaves de encriptacao 2: %d\n", ret);
        return -1;
    }

    ret = wc_ecc_set_curve(&eccPrivateKeySender, 32, ECC_SECP256K1);
    ret |= wc_ecc_set_curve(&eccPublicKeyReceiver, 32, ECC_SECP256K1);

    if(ret != 0)
    {
        printf("Erro ao setar a curva nas chaves de encriptacao: %d\n", ret);
        return -1;
    }

    byte out[128];
    word32 outSz = sizeof(out);

    ret = wc_ecc_encrypt(&eccPrivateKeySender, &eccPublicKeyReceiver, payload, sizeof(payload), out, &outSz, NULL);

    if(ret != 0)
    {
        printf("Erro ao encriptar: %d\n", ret);
        return -1;
    }

    // Desencriptando
    ret = wc_ecc_init(&eccPrivateKeyReceiver);
    ret |= wc_ecc_init(&eccPublicKeySender);

    if(ret != 0)
    {
        printf("Inicialização das chaves de desencriptacao falhou: %d\n", ret);
        return -1;
    }

    ret = wc_EccPrivateKeyDecode(ecc_private_key_sender, &idx, &eccPrivateKeySender, sizeof(ecc_private_key_sender));
    ret |= wc_EccPublicKeyDecode(ecc_public_key_receiver, &idx, &eccPublicKeyReceiver, sizeof(ecc_public_key_receiver));

    if(ret != 0)
    {
        printf("Erro decodificando as chaves de desencriptacao: %d\n", ret);
        return -1;
    }

    ret = wc_ecc_set_curve(&eccPrivateKeySender, 32, ECC_SECP256K1);
    ret |= wc_ecc_set_curve(&eccPublicKeyReceiver, 32, ECC_SECP256K1);

    if(ret != 0)
    {
        printf("Erro ao setar a curva nas chaves de desencriptacao: %d\n", ret);
        return -1;
    }

    outSz = sizeof(out);

    ret = wc_ecc_decrypt(&eccPrivateKeyReceiver, &eccPublicKeySender, payload, sizeof(payload), out, &outSz, NULL);

    if(ret != 0)
    {
        printf("Erro ao desencriptar: %d\n", ret);
        return -1;
    }

    // Verificando se as mensagens de entrada e saída são iguais.

    if(outSz != sizeof(payload))
    {
        printf("O tamanho das mensagens não bate: %d/%lu\n", outSz, sizeof(payload));
        return -1;
    }

    int i;
    for(i = 0; i < outSz; i++)
    {
        if(out[i] != payload[i])
        {
            printf("O byte %d da mensagem não bate: %d/%d\n", i, out[i], payload[i]);
            return -1;
        }
    }

    printf("A mensagem desencriptada é igual a original!\n");
    return 0;
}
#else

int main(void)
{
    printf("Not compiled in: Build wolfSSL with `./configure --enable-ecccustcurves CFLAGS=-DHAVE_ECC_KOBLITZ` or `WOLFSSL_CUSTOM_CURVES` and `HAVE_ECC_KOBLITZ`\n");
    return 0;
}

#endif
