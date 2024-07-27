#!/bin/bash

for i in {1,2,4}
do
	printf "####################### Assignment 2.$i #######################\n"

    cd assignment_2_$i/
    mkdir -p ../../report/tmp
    cp output/* ../../report/tmp
    cd ..

	printf "###############################################################\n\n\n"
done

