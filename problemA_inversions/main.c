#include <stdio.h>
#include <stdlib.h>

// Counts inversions via merge sort: whenever we take an element from the
// right half before the left half is exhausted, every remaining element
// in the left half forms an inversion with it.

static long long merge_count(long long *a, long long *tmp, int lo, int mid, int hi) {
	long long inv = 0;
	int i = lo, j = mid, k = lo;

	while (i < mid && j < hi) {
		if (a[i] <= a[j]) {
			tmp[k++] = a[i++];
		} else {
			inv += (mid - i);
			tmp[k++] = a[j++];
		}
	}
	while (i < mid) tmp[k++] = a[i++];
	while (j < hi) tmp[k++] = a[j++];
	for (int x = lo; x < hi; x++) a[x] = tmp[x];

	return inv;
}

static long long sort_count(long long *a, long long *tmp, int lo, int hi) {
	if (hi - lo <= 1) return 0;
	int mid = lo + (hi - lo) / 2;
	long long inv = sort_count(a, tmp, lo, mid);
	inv += sort_count(a, tmp, mid, hi);
	inv += merge_count(a, tmp, lo, mid, hi);
	return inv;
}

int main(void) {
	int n;
	if (scanf("%d", &n) != 1) return EXIT_FAILURE;

	long long *a = malloc(sizeof(long long) * n);
	long long *tmp = malloc(sizeof(long long) * n);
	for (int i = 0; i < n; i++) {
		if (scanf("%lld", &a[i]) != 1) return EXIT_FAILURE;
	}

	printf("%lld\n", sort_count(a, tmp, 0, n));

	free(a);
	free(tmp);
	return 0;
}
