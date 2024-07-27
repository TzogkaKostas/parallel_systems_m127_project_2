#!/bin/bash

for i in {1,2,4}
do
	printf "####################### Assignment 2.$i #######################\n"

    cd assignment_2_$i/
    rm -rf output/*
    make clean
    make
    python3 run_tests_2_$i.py
    cd ..

	printf "###############################################################\n\n\n"
done

