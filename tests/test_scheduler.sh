#!/usr/bin/env bash
# AI-assisted implementation using OpenAI ChatGPT.

set -euo pipefail

passed=0
failed=0

# Compare an actual result against an expected value.
check() {
    local name="$1"
    local actual="$2"
    local expected="$3"

    if [ "$actual" = "$expected" ]; then
        echo "PASS: $name"
        passed=$((passed + 1))
    else
        echo "FAIL: $name"
        echo "  Expected: $expected"
        echo "  Actual: $actual"
        failed=$((failed + 1))
    fi
}

# Verify average waiting times for the convoy workload.
for entry in fcfs:17.40 sjf:16.00 srtf:3.40 \
             rr:6.60 mlfq:7.00 lottery:7.60; do

    policy="${entry%:*}"
    expected="${entry#*:}"

    result=$(./scheduler workloads/convoy.txt "$policy" 4)

    actual=$(echo "$result" |
        awk '/^Average waiting:/ {print $3}')

    check "$policy convoy waiting time" "$actual" "$expected"
done

# Verify strict priority starvation.
result=$(./scheduler workloads/starvation.txt priority)

actual=$(echo "$result" |
    awk '/^Maximum waiting:/ {print $3}')

check "Strict priority maximum waiting" "$actual" "90"

# Verify priority aging.
result=$(./scheduler workloads/starvation.txt aging)

actual=$(echo "$result" |
    awk '/^Maximum waiting:/ {print $3}')

check "Aging maximum waiting" "$actual" "45"

# Verify I/O blocking.
result=$(./scheduler workloads/mixed.txt rr 4)

actual=$(echo "$result" |
    awk '/^Average waiting:/ {print $3}')

check "Mixed workload waiting time" "$actual" "16.20"

# Verify lottery execution count.
result=$(./lottery 100000)

actual=$(echo "$result" |
    awk '$1 ~ /^[0-9]+$/ {sum += $3}
         END {print sum}')

check "Lottery total wins" "$actual" "100000"

# Verify lottery fairness within one percentage point.
actual=$(echo "$result" |
    awk '$1 ~ /^[0-9]+$/ {
        if ($6 + 0 > 1.0) failures++
    }
    END {print failures + 0}')

check "Lottery fairness" "$actual" "0"

# Verify invalid policy rejection.
if ./scheduler workloads/convoy.txt invalid > /dev/null 2>&1; then
    check "Invalid policy rejection" "accepted" "rejected"
else
    check "Invalid policy rejection" "rejected" "rejected"
fi

echo
echo "Passed: $passed"
echo "Failed: $failed"

if [ "$failed" -ne 0 ]; then
    exit 1
fi