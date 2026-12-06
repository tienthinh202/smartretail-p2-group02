#!/usr/bin/env bash
# Runs every TC in tests/test_cases.md and compares the output with tests/expected/<ID>.txt
# Run from the repository root:  bash tests/run_tests.sh

mkdir -p bin
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o bin/p2 || exit 1

pass=0
fail=0

check() {
  id=$1
  shift
  if diff -q <("$@" 2>&1 | tr -d "\r") "tests/expected/$id.txt" > /dev/null; then
    pass=$((pass + 1))
  else
    echo "FAIL $id"
    fail=$((fail + 1))
  fi
}

check TC01  bin/p2 data/sample
check TC02  bash -c "bin/p2 data/full 2>/dev/null | grep -E 'sessions\)|^ANON-(9048|9074) '"
check TC03  bash -c "bin/p2 data/full 2>/dev/null | grep -E '^ANON-(9013|9047|9060|9088) |^Average dwell'"
check TC04a bash -c "bin/p2 data/full 2>&1 >/dev/null; echo exit=\$?"
check TC04b bash -c "bin/p2 data/edge/dirty 2>&1; echo exit=\$?"
check TC05  bash -c "bin/p2 data/edge/empty; echo exit=\$?"
check TC06  bash -c "bin/p2 data/full 2>/dev/null | grep -E 'sessions\)|^ANON-(9005|9071) '"
check TC07a bash -c "bin/p2 data/sample 2>/dev/null | grep -E '^P00(2|6|7) '"
check TC07b bash -c "bin/p2 data/full 2>/dev/null | grep -E '^P0(05|11|36) '"

echo "pass=$pass fail=$fail"
[ "$fail" -eq 0 ]
