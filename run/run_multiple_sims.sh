#!/bin/bash

IDENTIFIER="alfa95"
C0=400
alfa=0.95
END=5

mkdir -p save/

for ((i=1; i<=$END; i++))
do
    echo $C0 $alfa | ../build/run_sim.exe
    python ../src/plot.py
    mv rectangle_configs.svg save/rectangle_configs$IDENTIFIER.$i.svg
    mv footprints.svg save/footprints$IDENTIFIER.$i.svg
done