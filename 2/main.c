#include <stdlib.h>
#include <stdio.h>
#include <stdint.h> 
#include <stdbool.h>

// So fundamentally:
// the minimum number of rooms = the maximum overlaps
// we are searching to maximize overlaps

typedef struct { 
	uint64_t s; 
	uint64_t e; 
} Meeting ;

typedef struct { 
	uint64_t t ; 
	int8_t d ;
} Event ;

int32_t cmp(const void *a, const void *b) {
	const Event *ea = a, *eb = b ;
	if ( ea->t != eb->t ) return ea->t > eb->t - ea->t < eb->t ; 
	return ea->d - eb->d ;
}

int main ( int argc, char **argv ) { 
	if ( argc != 3 ) {
		fprintf ( stderr, "Usage: %s <m> <M>\n", argv[0] ) ;
		fprintf ( stderr, "m is the number of meetings\n" ) ;
		fprintf ( stderr, "M is a comma separated list of pairs start-end\n" ) ;
		fprintf ( stderr, "e.g. 1,2,1,3,2,3...\n" ) ;
		return EXIT_FAILURE;
	}

	// parse the array
	// ill assume its just comma separated 
	// and the user is smart enough to understand 
	// this :) 
	
	// using commas to determine n
	uint32_t n = 0 ;
	for ( uint32_t i = 0 ; argv[2][i] != '\0' ; i++ ) { 
		if ( argv[2][i] == ',' ) { 
			n++ ;
		}
	}
	n++ ;
	n /= 2 ;

	Meeting *M = malloc ( sizeof ( Meeting ) * n ) ; 
	if ( !M ) { 
		fprintf ( stderr, "Error: Memory allocation failed\n" ) ;
		return EXIT_FAILURE;
	}	
	char *p = argv[2] ;
	char *e = NULL ;
	uint32_t idx = 0 ; 

	while ( *p ) { 
		uint64_t num = strtoul ( p, &e, 10 ) ;
		if ( p == e ) {
			fprintf ( stderr, "Error: Invalid number in input: %s\n", p );
			free ( M ) ;
			return EXIT_FAILURE;
		}
		(M + idx)->s = num ;
		p = (*e == ',') ? e + 1 : e ;

		num = strtoul ( p, &e, 10 ) ;
		if ( p == e ) {
			fprintf ( stderr, "Error: Invalid number in input: %s\n", p );
			free ( M ) ;
			return EXIT_FAILURE;
		}
		(M + idx)->e = num ;
		p = (*e == ',') ? e + 1 : e ;

		idx++;
	}

	// -- actual algorithm --
	Event *events = malloc ( sizeof ( Event ) * n * 2 ) ;
	if ( !events ) {
		fprintf ( stderr, "Error: Memory allocation failed\n" ) ;
		free ( M ) ;
		return EXIT_FAILURE;
	}

	// O(n) to create events
	for (uint32_t i = 0 ; i < n ; i++ ) {
		*(events + i * 2) = (Event){ .t = (M + i)->s, .d = 1 } ;
		*(events + i * 2 + 1) = (Event){ .t = (M + i)->e, .d = -1 } ;
	}

	// O(n log n) to sort events
	qsort ( events, n * 2, sizeof (Event), cmp ) ;

	int32_t curr = 0, max_rooms = 0 ;

	// Omega(2n) = O(n) to find max overlaps
	for (uint32_t i = 0; i < 2 * n ; i++ ) { 
		curr += (events + i)->d ;
		if ( curr > max_rooms ) { 
			max_rooms = curr ;
		}
	}
	// -- end of actual algorithm --

	printf ( "%d", max_rooms + 1 ) ; 

	free ( M ) ;
	free ( events ) ;

	return 0 ;
}



