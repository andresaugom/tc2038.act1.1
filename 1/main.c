#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

// Inversion: 
// - A pair of indices (i, j)
// - i < j 
// - A[i] > A[j]

bool is_inversion ( uint32_t *A, uint32_t i, uint32_t j ) { 
	if ( *(A + i) > *(A + j) ) { 
		return i < j ;
	}

	return false ;
}

uint32_t main ( uint32_t argc, char **argv ) { 
	if ( argc != 2 ) { 
		fprintf ( stderr, "Usage: %s <A>\n", argv[0] );
		fprintf ( stderr, "\n<A> is a comma separated list of integer numbers\n" ); 
		return EXIT_FAILURE;
	}

	// parse the array
	// ill assume its just comma separated 
	// and the user is smart enough to understand 
	// this :) 
	
	// using commas to determine n
	uint32_t n = 0 ;
	for ( uint32_t i = 0; argv[1][i] != '\0'; i++ ) { 
		if ( argv[1][i] == ',' ) { 
			n++;
		}
	}
	n++;

	uint32_t *A = malloc ( sizeof ( uint32_t ) * n ) ; 
	char *p = argv[1] ;
	char *e = NULL ;
	int idx = 0 ; 

	while ( *p ) { 
		uint64_t num = strtol ( p, &e, 10 ) ;
		if ( p == e ) {
			fprintf ( stderr, "Error: Invalid number in input: %s\n", p );
			return EXIT_FAILURE;
		}
		A[idx++] = (uint64_t)num ;
		p = (*e == ',') ? e + 1 : e ;
	}

	uint64_t c = 0 ;
	
	// -- actual algorithm -- 
	// O(n log n) algorithm to count inversions in an array
	// not O(n^2) because we are starting j = i + 1
	for ( uint32_t i = 0 ; i < n - 1 ; i++ ) {
		for ( uint32_t j = i + 1 ; j < n ; j++ ) { 
			if ( is_inversion ( A, i, j ) ) {
				c++ ;
			}
		}
	}
	// -- end of actual algorithm --

	printf ("%d", c) ;

	return 0 ;

}


