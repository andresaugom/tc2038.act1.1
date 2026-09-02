#include <stdio.h>
#include <stdlib.h>

// Minimum rooms = max number of meetings overlapping at any instant.
// Sweep start (+1) and end (-1) events in time order; ties put the end
// event first so a meeting ending at t doesn't count as overlapping one
// starting at t.

typedef struct {
	long long t;
	int d;
} Event;

static int cmp(const void *a, const void *b) {
	const Event *ea = a, *eb = b;
	if (ea->t != eb->t) return (ea->t > eb->t) - (ea->t < eb->t);
	return ea->d - eb->d;
}

int main(void) {
	int m;
	if (scanf("%d", &m) != 1) return EXIT_FAILURE;

	Event *events = malloc(sizeof(Event) * 2 * m);
	for (int i = 0; i < m; i++) {
		long long s, e;
		if (scanf("%lld %lld", &s, &e) != 2) return EXIT_FAILURE;
		events[2 * i] = (Event){ .t = s, .d = 1 };
		events[2 * i + 1] = (Event){ .t = e, .d = -1 };
	}

	qsort(events, 2 * m, sizeof(Event), cmp);

	int curr = 0, rooms = 0;
	for (int i = 0; i < 2 * m; i++) {
		curr += events[i].d;
		if (curr > rooms) rooms = curr;
	}

	printf("%d\n", rooms);

	free(events);
	return 0;
}
