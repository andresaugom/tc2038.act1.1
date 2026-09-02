#include <stdio.h>
#include <stdlib.h>

// Standard 0/1 knapsack DP, rolled into a 1D array of size T+1.
// dp[t] = best value achievable with time budget exactly <= t so far.
// Iterating t downward per item keeps each item used at most once.

int main(void) {
	int n, T;
	if (scanf("%d %d", &n, &T) != 2) return EXIT_FAILURE;

	int *time = malloc(sizeof(int) * n);
	long long *value = malloc(sizeof(long long) * n);
	for (int i = 0; i < n; i++) {
		if (scanf("%d %lld", &time[i], &value[i]) != 2) return EXIT_FAILURE;
	}

	long long *dp = calloc(T + 1, sizeof(long long));
	for (int i = 0; i < n; i++) {
		for (int t = T; t >= time[i]; t--) {
			long long candidate = dp[t - time[i]] + value[i];
			if (candidate > dp[t]) dp[t] = candidate;
		}
	}

	printf("%lld\n", dp[T]);

	free(time);
	free(value);
	free(dp);
	return 0;
}
