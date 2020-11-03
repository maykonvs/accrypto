Projeto para teste comparativo de performance entre os métodos de criptografia e hash utilizados pelos blockchains genéricos mais populares.

## Instalando o wolfssl

Os algoritmos utilizados para comparação de performance entre os métodos de criptotrafia e hash são os disponíveis na biblioteca wolfssl. Portanto é necessário instalá-lo, processo que é descrito em https://www.wolfssl.com/docs/wolfssl-manual/ch2/, porém algumas configurações diferentes das padrões são necessárias, então siga os passos descritos na seção do sistema operacional que será utilizado:

### macOS e Linux

1. Baixar o wolfssl:
    1. http://wolfssl.com/wolfSSL/download/downloadForm.php;
    1. Não precisa preencher o formulário, só escolher o pacote do wolfssl e clicar em "Download";
1. Descompacte o arquivo baixado em uma pasta para bibliotecas, ex: libs:
1. Navegue até a pasta;
1. Configure a compilação do wolfssl habilitando as curvas customizadas do ECC, o koblitz (secp256k1) e a encriptação ECC;
    1. `./configure --enable-ecccustcurves --enable-eccencrypt CFLAGS=-DHAVE_ECC_KOBLITZ`
1. Instale o wolfssl:
    1. `make install`;
 
### Windows

Ainda não testei o sistema no Windows portanto não tenho os passos de instalação nele.

## Compilando e rodando os algoritmos de teste

Para compilar o rodar os algoritmos de teste basta seguir os passos para o sistema operacional que está sendo utilizado.

### macOS e Linux

gcc <source.c> -lwolfssl -o <output.out>
./<output.out>

### Windows

Ainda não testei este projeto no Windows, portanto não tenho o passo-a-passo para ele.
