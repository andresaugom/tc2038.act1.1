#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

// time = bad
// value = good
//
typedef struct {
	int32_t t;
	int32_t v;
} Module ;

static int32_t best = 0 ;

// compare by ratio
// ratio always good / bad
int cmp ( const void *a, const void *b ) {
	Module *ma = (Module*)a, *mb = (Module*)b ;
	double mar = ma->v / ma->t, mbr = mb->v / mb->t ;
	double diff = mbr - mar ;
	return ( ( diff > 0 ) - ( diff < 0 ) ) ;
}

// M is the array of modules
// n is number of modules
// l is level
// t is time
// p is profit
// c is capacity
double bound ( Module *M, int32_t n, int32_t l, uint32_t t, uint32_t p, uint32_t c ) {
	double b = p ;
	int32_t cl = c - t ;
	int32_t i = l ;

	while ( i < n && (M + i)->t <= cl ) {
		cl -= (M + i)->t ;
		b += (M + i)->v ;
		i++ ;
	}

	if ( i < n ) {
		b += (double)(M + i)->v * cl / (M + i)->t ;
	}
	return b;
}

void branch_and_bound ( Module *M, int32_t n, int32_t l, uint32_t t, uint32_t p, uint32_t c ) {
	if ( t > c ) return ;
	if ( p > best ) best = p ;
	if ( l == n ) return ;

	if ( bound ( M, n, l, t, p, c ) <= best ) return ;

	// taking it
	branch_and_bound ( M, n, l + 1, t + (M + l)->t, p + (M + l)->v, c ) ;
	// not taking it
	branch_and_bound ( M, n, l + 1, t, p, c ) ;
}

int knapsack ( Module *M, int32_t n, uint32_t c ) {
	qsort ( M, n, sizeof (Module), cmp) ;
	best = 0 ;
	branch_and_bound ( M, n, 0, 0, 0, c ) ;
	return best ;
}

int main ( int argc, char **argv ) {
	if ( argc != 4 ) {
		fprintf ( stderr, "Usage: %s <m> <t> <M>\n", argv[0] ) ;
		fprintf ( stderr, "m is the number of modules\n" ) ;
		fprintf ( stderr, "t is the time budget\n" ) ;
		fprintf ( stderr, "M is a comma separated list of pairs value-time\n" ) ;
		fprintf ( stderr, "e.g. 1,2,1,3,2,3...\n" ) ;
		return EXIT_FAILURE;
	}

	// parse the array
	// ill assume its just comma separated
	// and the user is smart enough to understand
	// this :)

	// using commas to determine n
	int32_t n = 0 ;
	for ( int32_t i = 0 ; argv[3][i] != '\0' ; i++ ) {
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
	int32_t t = atoi ( argv[2] ) ;
	char *p = argv[3] ;
	char *e = NULL ;
	int32_t idx = 0 ;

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

	printf ("%d", knapsack (M, n, t) ) ;

	return 0 ;
}
