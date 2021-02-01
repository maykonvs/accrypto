#!/bin/bash

NUM_SIMS=10
BENCHMARKS_FOLDER='benchmarks'

for i in $(seq 1 $NUM_SIMS);
do
    bash simulate.sh
    cd $BENCHMARKS_FOLDER
    bash ../../arm-gem5-rsk/read_results.sh results.ini
    mv results.txt results_$i.txt
    cd ../
done;