#!/bin/bash

#Change <num> to adjust the number of beams
num=10000

for pos in {-65..65..10}
do
	echo "Current beam position : ${pos}"

	sed -e "s/POS/${pos}/g" -e "s/NUM/${num}/g" run.mac > run_${pos}.mac

	./calib run_${pos}.mac

	rm run_${pos}.mac

done

hadd -f output.root output_*.root

rm output_*.root
