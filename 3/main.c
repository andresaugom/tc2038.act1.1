#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct { 
	int32_t v ;
	uint32_t t ; 
} Module ; 

typedef struct { 
	uint32_t l ;
	int32_t p ;
	uint32_t b ; 
	uint32_t t ;
} Node ;

// evidently a bnb

int32_t cmp ( void *a, void *b ) {
	double r1 = (double)(Module*)a->v / (Module*)a->t, 
	       r2 = (double)(Module*)b->v / (Module*)b->t ;
	return r1 > r2; 
}

int32_t bound ( Node *u, uint32_t n, uint32_t t, Module *arr ) { 
	if ( u->t >= t ) return 0;

	int32_t profit_bound = u->p ;
	uint32_t j = u->l + 1 ;
	uint32_t total_time = u->t ;

	while ( ( j < n ) && (total_time + (arr + j)->t <= t ) ) {
		total_time += (arr + j)->t ;
		profit_bound += (arr + j)->v ;
		j++ ;
	}
	if ( j < n ) {
		profit_bound += ( t - total_time ) * (arr + j)->v / (arr + j)->t ;
	}

	return profit_bound ;
}

int main ( int argc, char **argv ) {
	if ( argc != 4 ) {
		fprintf ( stderr, "Usage: %s <m> <T> <M>\n", argv[0] ) ;
		fprintf ( stderr, "m is the number of modules\n" ) ;
		fprintf ( stderr, "T is the available budget\n" ) ;
		fprintf ( stderr, "M is a comma separated list of pairs value, time\n" ) ;
		fprintf ( stderr, "e.g. 1,2,1,3,2,3...\n" ) ;
		return EXIT_FAILURE;
	}

	uint64_t T = stoul ( argv[2] ) ;

	// parse the array
	// ill assume its just comma separated 
	// and the user is smart enough to understand 
	// this :) 
	
	// using commas to determine n
	uint32_t n = 0 ;
	for ( uint32_t i = 0 ; argv[3][i] != '\0' ; i++ ) { 
		if ( argv[3][i] == ',' ) { 
			n++ ;
		}
	}
	n++ ;
	n /= 2 ;

	Module *M = malloc ( sizeof ( Module ) * n ) ; 
	if ( !M ) { 
		fprintf ( stderr, "Error: Memory allocation failed\n" ) ;
		return EXIT_FAILURE;
	}	
	char *p = argv[3] ;
	char *e = NULL ;
	uint32_t idx = 0 ; 

	while ( *p ) { 
		uint64_t num = strtoul ( p, &e, 10 ) ;
		if ( p == e ) {
			fprintf ( stderr, "Error: Invalid number in input: %s\n", p );
			free ( M ) ;
			return EXIT_FAILURE;
		}
		(M + idx)->v = num ;
		p = (*e == ',') ? e + 1 : e ;

		num = strtoul ( p, &e, 10 ) ;
		if ( p == e ) {
			fprintf ( stderr, "Error: Invalid number in input: %s\n", p );
			free ( M ) ;
			return EXIT_FAILURE;
		}
		(M + idx)->t = num ;
		p = (*e == ',') ? e + 1 : e ;

		idx++;
	}

	// -- actual algorithm 
	qsort ( M, n, sizeof ( Module ), cmp) ;

	// allocate memory for the queue
	Node *Q = malloc ( sizeof ( Node ) * n * 2 ) ;

	Node u, v ;


