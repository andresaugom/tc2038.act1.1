#!/bin/sh
# Builds each problem and runs its tests/*.in against tests/*.expected.
set -e

problems="problemA_inversions problemB_rooms problemC_knapsack"
fail=0

for p in $problems; do
	gcc -std=c11 -O2 -o "$p/main" "$p/main.c"
	for infile in "$p"/tests/*.in; do
		expfile="${infile%.in}.expected"
		got=$(./"$p/main" < "$infile")
		want=$(cat "$expfile")
		if [ "$got" = "$want" ]; then
			echo "PASS $infile"
		else
			echo "FAIL $infile (got '$got', want '$want')"
			fail=1
		fi
	done
	rm -f "$p/main"
done

exit $fail
