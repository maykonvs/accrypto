Projeto para teste comparativo de performance entre os métodos de criptografia e hash utilizados pelos blockchains genéricos mais populares.

## macOS

Primeiro é necessário instalar o wolfssl. Se possuir o homebrew instalado basta rodar o comando abaixo no terminal:

brew install wolfssl

Se não tiver homebrew siga o link listado na seção "Instalando o wolfssl".

Com o wolfssl instalado basta utilizar o gcc para compilar os códigos de teste gerando executáveis. Para isto é preciso linkar a biblioteca do wolfssl no comando de compilação, como mostrado no comando abaixo:

gcc <source.c> -lwolfssl -o <output.out>

## Linux

Ainda não testei este projeto no Linux, portanto não tenho o passo-a-passo para ele.

## Windows

Ainda não testei este projeto no Windows, portanto não tenho o passo-a-passo para ele.

## Instalando o wolfssl

Os algoritmos utilizados para comparação de performance entre os métoos de criptotrafia e hash são os disponíveis na biblioteca wolfssl.

Caso os métodos de instalação listados acima não serviram para o seu sistema é possível seguir o manual de wolfssl, que ensina como fazer o download do código-fonte e como compilá-lo:  
https://www.wolfssl.com/docs/wolfssl-manual/ch2/
