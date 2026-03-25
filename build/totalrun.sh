#!/bin/bash
#This bash file simulates "calib" by automatically altering the beam positions for 10 cm each.

#-------------------------------------------------------------------------------------------------
#File directions
#-------------------------------------------------------------------------------------------------
PROJECT_DIR="/home/sejunkang/calib"
BUILD_DIR="$PROJECT_DIR/build"
INCLUDE_DIR="$PROJECT_DIR/include"

#-------------------------------------------------------------------------------------------------
#The function to execute in the terminal
#Type "run" to the terminal to simulate at one certain beam position.
#-------------------------------------------------------------------------------------------------
run() { 
	cd "$BUILD_DIR"
	make
    ./calib run.mac
	root -l -b -q photoncounting.C 
}

#-------------------------------------------------------------------------------------------------
#The total simulation for all beam positions
#If totalrun.sh is executed, the NPE records for each beam position are saved in the calib/records directory as a txt file.
#-------------------------------------------------------------------------------------------------
cd "$INCLUDE_DIR"

#The total simulation runtime, accumulated for all beam positions, are measured and displayed at the end of the simulation.
start=$(date +%s)

for dist in 10 20 30 40 50 60 70 80 90 100 110 120 130 140	#Set of beam positions to simulate
do 	
	#Edit the beam position in dist.hh. The dist.hh file before modification is preserved as dist.hh.bak.
	sed -i.bak -E \
    	"s/^(constexpr[[:space:]]+int[[:space:]]+dist[[:space:]]*=[[:space:]]*)[0-9]+;/\1$dist;/" \
    	"$INCLUDE_DIR/dist.hh"
	
	#Save the NPE values as txt file
	run | tee >(grep "1. Mean NPE (Based on QE & AR) = " >> $PROJECT_DIR/results.txt)
done	

end=$(date +%s)

#Calculate the total runtime
runtime=$((end - start))

#-------------------------------------------------------------------------------------------------
#Convert the runtime as Day-Hour-Minuite-Second form
#-------------------------------------------------------------------------------------------------
day=$((runtime / 86400))
hour=$(((runtime % 86400) / 3600))
min=$(((runtime % 3600) / 60))
sec=$((runtime % 60)) 

echo "Simulation time = $day day $hour hour $min min $sec sec"