Project for comparative performance testing between the encryption and hashing methods used by the most popular generic blockchains.

## Installing wolfSSL

The algorithms used to compare the performance between the encryption and hash methods are those available in the wolfSSL library. Therefore, it is necessary to install it, a process that is described at https://www.wolfssl.com/docs/wolfssl-manual/ch2/. However, some configurations different from the defaults are required, so follow the steps described in the section for the operating system that will be used:

### macOS and Linux

1. Download wolfSSL:
    1. http://wolfssl.com/wolfSSL/download/downloadForm.php;
    1. There is no need to fill out the form, just choose the wolfSSL package and click "Download";
1. Unzip the downloaded file into a libraries folder, e.g., libs:
1. Navigate to the folder;
1. Configure the wolfSSL build by enabling custom ECC curves, Koblitz (secp256k1), and ECC encryption;
    1. `./configure --enable-ecccustcurves --enable-eccencrypt CFLAGS=-DHAVE_ECC_KOBLITZ`
1. Install wolfSSL:
    1. `make install`;
 
### Windows

I haven't tested the system on Windows yet, so I don't have the installation steps for it.

## Compiling and running the test algorithms

To compile and run the test algorithms, simply follow the steps for the operating system being used or the steps to create a docker image and container.

### macOS and Linux

```shell
gcc <source.c> -lwolfssl -o <output.out>
./<output.out>

```

### Windows

I haven't tested this project on Windows yet, so I don't have the step-by-step for it.

### Docker

For Docker, first you need to build the images and containers:

```shell
docker build --tag <tag_img:tag_ver> .
docker run -dit -v "$PWD":/usr/local/src/accrypto --name <container_name> <tag_img:tag_ver>

```

After this, you can attach a shell to the container and then compile the algorithms. To compile the hash test algorithms (sha*.c), run the commands below.

```shell
arm-linux-gnueabihf-gcc --static <source.c> -lwolfssl -o <output.out>

```

To compile the encryption algorithms (ecc*.c and rsa*.c), run the commands below.

```shell
arm-linux-gnueabihf-gcc --static <source.c> -lwolfssl -lm -lpthread -o <output.out>

```

After compiling, you can run the simulations using gem5:

```shell
../gem5/build/ARM/gem5.opt ../gem5/configs/example/arm/starter_se.py --cpu="minor" <output.out>

```

To run the simulation and collect benchmark data:

```shell
../gem5/build/ARM/gem5.opt -d se_results/<output> ../gem5/configs/example/arm/starter_se.py --cpu="minor" <output.out>

```

## Generating the keys

The (de)encryption keys are committed in the repository, but it is possible to generate new keys to run the algorithm tests. I haven't implemented an automatic way to replace the keys or pass them as parameters yet, so the process is manual and will show changes in the repository files; therefore, after testing, undo the modifications in git (`git checkout .`).

It is planned to create management commands that can generate keys and also provide a way to pass which keys to use in the tests via compilation parameters.

### Key formats

Below is shown how to generate the keys in "pem" and "der" formats. However, only "der" is necessary, which is where the bytes are taken from to be placed in the header arrays (for more details see the Headers section). The "pem" keys are kept for testing other algorithms with other libraries that use this format.

### RSA

The commands below generate the keys in "pem" format.

```shell
openssl genrsa -out private.pem 512
openssl rsa -in private.pem -outform PEM -pubout -out public.pem

```

To convert them to "der" format, simply run the commands below, replacing the filenames with the ones generated in the previous commands.

```shell
openssl rsa -inform pem -in private.pem -outform der -out private.der
openssl rsa -inform pem -pubin -in public.pem -outform der -pubout -out public.der

```

### ECC

The commands below generate the keys in "pem" format.

```shell
openssl ecparam -name secp256k1 -genkey -out private.pem
openssl ec -in private.pem -pubout -out public.pem

```

To convert them to "der" format, simply run the commands below, replacing the filenames with the ones generated in the previous commands.

```shell
openssl ec -inform pem -in private.pem -outform der -out private.der
openssl ec -inform pem -pubin -in public.pem -outform der -pubout -out public.der

```

It is important to note that in the case of ECC, public and private keys are required for both the element sending the message and the element receiving the message, totaling 4 keys.

### Headers

Just generating the "der" key files is not enough for the algorithms to start using them. Now it is necessary to extract their bytes using any hex editor, and then copy and paste them into the specific arrays within the headers (`rsa_keys.h` for RSA algorithms and `ecc_keys.h` for ECC algorithms).

This process is done manually.

### Key verification

To verify if the keys are valid, you can compile and run the `rsa_keys_test.c` and `ecc_keys_test.c` tests.
