#!/bin/bash
#SBATCH -N 1
#SBATCH -n 1
#SBATCH --output=logs/slurm-%j.out
#SBATCH --cpus-per-task=50

export OMP_NUM_THREADS=1
export OPENBLAS_NUM_THREADS=1
export MKL_NUM_THREADS=1

export G4FORCENUMBEROFTHREADS=50

#Run simulation for 14 different positions
./run_all.sh
