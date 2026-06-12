#!/bin/bash

set -e

cd project1 && bash run.sh && cd ..

cd project2 && bash run.sh && cd ..

cd project3 && bash run.sh && cd ..

cd project4 && bash run.sh && cd ..

cd project5 && bash run.sh && cd ..

cd project6 && bash run.sh && cd ..

cd project7 && bash run.sh && cd ..

cd project8 && bash run.sh && cd ..


gcc -o E_graph E_graph.c -lm

./E_graph

gnuplot E_graph.pl

platex 20260525_1.tex
dvipdfmx 20260525_1.dvi
xdg-open 20260525_1.pdf
