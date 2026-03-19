//
// COMP/XJCO3221 Parallel Computation Coursework 2: MPI / Distributed Memory Parallelism.
//


//
// Includes.
//

// Standard includes.
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// The MPI library.
#include <mpi.h>

// The include file for this coursework. Do not change the routines in "cwk2_extra.h", and this will be changed
// with a different file for the purposes of assessment.
#include "cwk2_extra.h"


//
//
//
int main( int argc, char *argv[] )
{
	//
	// Initialisation.
	//

	// Start MPI and get the rank of this process.
	int numprocs, rank;
	MPI_Init( &argc, &argv );
	MPI_Comm_size( MPI_COMM_WORLD, &numprocs );
	MPI_Comm_rank( MPI_COMM_WORLD, &rank );

	// At the start of the calculation, only rank 0 knows the matrix/vector size N and the values of both
	// the vector and the matrix. For this assessment, N is extracted from command line arguments and the
	// vector and matrix are randomised by the routine initialiseRank0() in cwk2_extras.h
	int N=0;
	float *A=NULL, *x=NULL, *b=NULL;
	if( initialiseRank0(argc,argv,numprocs,rank,&N,&A,&x,&b)==-1 )	// Allocates memory for A, x and b; initialises A and x.
	{
		MPI_Finalize();												// initialiseRank0() returns -1 if there was a problem.
		return EXIT_FAILURE;
	}

	//
	// Perform matrix-vector multiplication in parallel.
	//

	// Start the timing.
	double startTime = MPI_Wtime();

	// Step 1. Communicate N from rank 0 to all processes using MPI functions.
		// Broadcast N (Pointer to Data), Size to be sent, data type, rank N is defined on, communicator

	// Binary Tree
	// Check if power of 2
	if((numprocs&(numprocs-1))==0){
		int lev=1;
		// finds number of levels in tree
		while(1 << lev <= numprocs) lev++;
		// go level by level
		for(int curr=0; curr < lev; curr++){
			int dist=1<<curr;
			if(rank < dist){
				int send = rank + dist;
				if(rank + dist < numprocs){
					MPI_Send(&N, 1, MPI_INT, send, 0, MPI_COMM_WORLD);
				}
			}
			else if(rank < dist * 2){
				int recv = rank - dist;
				MPI_Recv(&N, 1, MPI_INT, recv, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
			}
		}
	}
	// Not power of 2
	else{
		MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);
	}

	// Step 2. All process allocate local memory based on N, where N is divisible by numprocs.
	int splitN = N / numprocs;
	if(rank > 0){
		A = (float*) malloc(splitN*N * sizeof(float));
		x = (float*) malloc(N * sizeof(float));
		b = (float*) malloc(splitN * sizeof(float));
	}
	// Step 3. Distribute the full vector from rank x to all processes.
	MPI_Bcast(x, N, MPI_FLOAT, 0, MPI_COMM_WORLD);

	// Step 4. Distribute rows of the matrix A to all processes.
	MPI_Scatter(A, splitN*N, MPI_FLOAT, A, splitN*N, MPI_FLOAT,0, MPI_COMM_WORLD);

	// Step 5. Perform the calculations on each process.
	for(int row=0; row<splitN; row++){
		float sum=0.f;
		for(int col=0; col<N; col++){
			sum += A[row*N+col] * x[col];
		}
		b[row]=sum; 
	}

	// Step 6. Communicate the full solution vector back to rank 0.
	MPI_Gather(b, splitN, MPI_FLOAT,b, splitN, MPI_FLOAT, 0, MPI_COMM_WORLD);

	//
	// Check the answer on rank 0 in serial. Also output the result of the timing.
	//
	if( rank==0 )
	{
		// Time for the parallel computation.
		printf( "Parallel calculation took a total time %g s.\n", MPI_Wtime() - startTime );

		// Call the check routine "checkAgainstSerial()" in cwk2_extra.h, which prints messages explaining if the parallel calculation
		// matches the serial one, to within floating-point precision.
		checkAgainstSerial(A,x,b,N);					// Do NOT modify this call or the function in cwk2_extra.h 
	}

	//
	// Finalise.
	//

	// Free up all dynamically-allocated memory.
	if( rank==0 )
	{
		free( x );
		free( A );
		free( b );
	}

	// Tell MPI to free up resources, then quit.
	MPI_Finalize();
	return EXIT_SUCCESS;
}

