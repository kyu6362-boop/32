#!/bin/bash

set -e

gcc -o program/data_generate   program/data_generate.c   -lm
#gcc -o program/ae_train         program/ae_train1.c         -lm
#gcc -o program/dae_train        program/dae_train1.c        -lm
gcc -o program/ae_encoder_test  program/ae_encoder1_test.c  -lm
gcc -o program/ae_decoder_test  program/ae_decoder1_test.c  -lm
gcc -o program/evaluation       program/evaluation.c              -lm

cd program && ./data_generate && cd ..

#cd program && ./ae_train && cd ..

#cd program && ./dae_train && cd ..

cd program && ./ae_encoder_test && cd ..

cd program && ./ae_decoder_test && cd ..



cd program && ./evaluation && cd ..

gnuplot graph.pl

cd report && platex report.tex && dvipdfmx report.dvi && cd ..

