#!/usr/bin/bash
#variant 35

#Makes bash stop with an error if the script uses a variable that was never set
set -u

cd "$(dirname "$0")" || exit 1

if ! gcc -std=c11 -Wall -Wextra -Wpedantic variant_35_2.c -o variant_35_2; then
    echo "Compilation failed."
    exit 1
fi
 
passed=0
total=0
actual="$(mktemp)" || exit 1
trap 'rm -f "$actual"' EXIT
 
for input in tests/test_*.in; do
    total=$((total + 1))
    expected="${input%.in}.expected"
    echo "============================================================"
    echo "Test $total — $input"
    echo "INPUT:"
    cat "$input"
    echo "EXPECTED OUTPUT:"
    cat "$expected"
 
    if ./variant_35_2 "$input" "$actual"; then
        echo "ACTUAL OUTPUT:"
        cat "$actual"
        if diff -u "$expected" "$actual"; then
            echo "Result: PASS"
            passed=$((passed + 1))
        else
            echo "Result: FAIL (outputs differ)"
        fi
    else
        echo "Result: FAIL (program error)"
        fi
    echo
done

echo "SUMMARY: $passed of $total tests passed."
if [ "$passed" -eq "$total" ] && [ "$total" -eq 10 ]; then
    echo "All tests passed."
    exit 0
else
    echo "Some tests failed."
    exit 1
fi
                                                                                                                                                                
