#!/bin/bash

EXECUTABLES_FOLDER='executables'
EXECUTABLES=$(find $EXECUTABLES_FOLDER -type f -name "*.out")

BENCHMARKS_FOLDER='benchmarks'

if [ ! -d $BENCHMARKS_FOLDER ];
then
  echo criando pasta de benchmarks
  mkdir $BENCHMARKS_FOLDER
fi;

OUT_FILE=$BENCHMARKS_FOLDER/results.ini

# Verificando se já existe o arquivo de saída.
# Neste caso deleta ele para criar um novo.
if [ -f "$OUT_FILE" ]; then
  rm $OUT_FILE
fi

PARAMETERS=(
  'system.cpu_cluster.cpus.cpi' 
  'system.cpu_cluster.cpus.committedInsts'
  'system.cpu_cluster.cpus.numCycles'
)

echo '[Benchmarks]' >> $OUT_FILE

for executable in ${EXECUTABLES[*]};
do
    B=$(basename -s .out $executable)
    echo $B >> $OUT_FILE
done

echo '[Parameters]' >> $OUT_FILE

for parameter in ${PARAMETERS[*]};
do
    echo $parameter >> $OUT_FILE
done

echo '[Output]' >> $OUT_FILE
echo 'results.txt' >> $OUT_FILE
