FROM ubuntu:latest

ARG DEBIAN_FRONTEND=noninteractive
ENV TZ=America/Sao_Paulo

RUN apt-get update
#RUN apt-get install -y build-essential git m4 scons zlib1g zlib1g-dev libprotobuf-dev protobuf-compiler libprotoc-dev libgoogle-perftools-dev python-dev python libboost-all-dev
RUN apt-get install -y wget 
RUN apt-get install -y curl
RUN apt-get install -y build-essential 
RUN apt-get install -y git 
RUN apt-get install -y m4 
RUN apt-get install -y scons 
RUN apt-get install -y zlib1g 
RUN apt-get install -y zlib1g-dev 
RUN apt-get install -y libprotobuf-dev 
RUN apt-get install -y protobuf-compiler 
RUN apt-get install -y libprotoc-dev 
RUN apt-get install -y libgoogle-perftools-dev 
RUN apt-get install -y python-dev 
RUN apt-get install -y python 
RUN apt-get install -y libboost-all-dev
RUN apt-get install -y python-pyasn1
RUN apt-get install -y python-pyasn1-modules
RUN apt-get clean

# Instalando o pip
RUN curl https://bootstrap.pypa.io/get-pip.py -o get-pip.py
RUN python3 get-pip.py

# Instalando requisitos do scons para o python
RUN python3 -m pip install --upgrade pip
RUN python3 -m pip install six

# Pegando source code
WORKDIR /usr/local/src
RUN wget https://raw.githubusercontent.com/arm-university/arm-gem5-rsk/master/clone.sh
RUN bash clone.sh

# Instalando requisitos do scons para o python
WORKDIR /
RUN python get-pip.py
RUN python -m pip install --upgrade pip
RUN python -m pip install six

# Gerando código
WORKDIR /usr/local/src/gem5
RUN scons build/ARM/gem5.opt -j4 # parallel build

ENTRYPOINT bash
