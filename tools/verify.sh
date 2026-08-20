#!/bin/sh
# Verify one or more problem directories.
#
#   sh tools/verify.sh problems/day01-1-*
#   sh tools/verify.sh problems/day01-*
#
# Reference sources must compile with zero warnings AND pass every assertion.
# Generated practice sources must compile with zero warnings; they are expected
# to fail their assertions, so they are not run.
fail=0
for d in "$@"; do
    [ -d "$d" ] || continue
    tag=$(basename "$d")
    err="build/err_$tag.txt"
    mkdir -p build
    for f in "$d"/_reference/exercises/*.cpp "$d"/_reference/solution.cpp; do
        [ -f "$f" ] || continue
        out="build/ref_${tag}_$(basename "$f" .cpp).exe"
        if ! g++ -std=c++17 -O2 -Wall -I tools "$f" -o "$out" 2>"$err"; then
            echo "COMPILE ERROR (reference) $f"
            cat "$err"
            fail=1
            continue
        fi
        if [ -s "$err" ]; then
            echo "WARNING (reference) $f"
            cat "$err"
            fail=1
        fi
        if ! "./$out"; then fail=1; fi
    done
    for f in "$d"/exercises/*.cpp "$d"/solution.cpp; do
        [ -f "$f" ] || continue
        out="build/stu_${tag}_$(basename "$f" .cpp).exe"
        if ! g++ -std=c++17 -O2 -Wall -I tools "$f" -o "$out" 2>"$err"; then
            echo "COMPILE ERROR (generated) $f"
            cat "$err"
            fail=1
            continue
        fi
        if [ -s "$err" ]; then
            echo "WARNING (generated) $f"
            cat "$err"
            fail=1
        fi
    done
    rm -f "$err"
done
if [ $fail -eq 0 ]; then
    echo "VERIFY OK"
else
    echo "VERIFY FAILED"
fi
exit $fail
