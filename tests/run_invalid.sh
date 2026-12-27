#!/bin/bash
# Runs ./cub3D on every map in maps/invalid and checks that each one
# prints "Error" first and exits with a non-zero status.
# Usage (from the repo root, after make):
#   ./tests/run_invalid.sh              quick run
#   ./tests/run_invalid.sh --valgrind   same, and fails on any leak

BIN=./cub3D
pass=0
fail=0
for map in maps/invalid/*.cub; do
	if [ "$1" = "--valgrind" ]; then
		out=$(valgrind --leak-check=full --show-leak-kinds=all \
			--errors-for-leak-kinds=all --error-exitcode=42 \
			"$BIN" "$map" 2>&1 >/dev/null)
	else
		out=$("$BIN" "$map" 2>&1 >/dev/null)
	fi
	code=$?
	first=$(echo "$out" | grep -v '^==' | head -n 1)
	msg=$(echo "$out" | grep -v '^==' | sed -n 2p)
	if [ "$first" = "Error" ] && [ $code -ne 0 ] && [ $code -ne 42 ]; then
		pass=$((pass + 1))
		printf "OK    %-40s %s\n" "$map" "$msg"
	else
		fail=$((fail + 1))
		printf "FAIL  %-40s exit %d: %s\n" "$map" "$code" "$first"
	fi
done
echo "passed: $pass  failed: $fail"
[ $fail -eq 0 ]
