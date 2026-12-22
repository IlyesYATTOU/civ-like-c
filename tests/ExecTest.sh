#!/bin/bash

set +e

cd "$(dirname "$0")/.."

TEST_TARGETS=(
    "test_lists"
    "test_technologies"
    "test_cities"
    "test_unit"
    "test_deplacement"
    "test_map"
    "test_barbares"
    "test_sauvegarde"
)

TIMEOUT_PER_TEST="${TIMEOUT_PER_TEST:-10s}"

FAILED=()
PASSED=()
TIMEOUTED=()

echo "verification de snow local"
make req

echo "nettoyage"
make clean

echo "lancement des tests via make"
for test_target in "${TEST_TARGETS[@]}"; do
    echo "Running make ${test_target}..."
    timeout "$TIMEOUT_PER_TEST" make "$test_target"
    RESULT=$?

    if [ "$RESULT" -eq 0 ]; then
        PASSED+=("$test_target")
    elif [ "$RESULT" -eq 124 ]; then
        TIMEOUTED+=("$test_target")
    else
        FAILED+=("$test_target")
    fi
done

echo "Tests termines."

echo "Tests reussis : ${#PASSED[@]}"
if [ "${#PASSED[@]}" -eq 0 ]; then
    echo " - none"
else
    for test in "${PASSED[@]}"; do
        echo " - $test"
    done
fi

echo "Tests echoues : ${#FAILED[@]}"
if [ "${#FAILED[@]}" -eq 0 ]; then
    echo " - none"
else
    for test in "${FAILED[@]}"; do
        echo " - $test"
    done
fi

echo "Tests timeoutes : ${#TIMEOUTED[@]}"
if [ "${#TIMEOUTED[@]}" -eq 0 ]; then
    echo " - none"
else
    for test in "${TIMEOUTED[@]}"; do
        echo " - $test"
    done
fi

TOTAL=$(( ${#PASSED[@]} + ${#FAILED[@]} + ${#TIMEOUTED[@]} ))
TOTAL_SUCCESS=${#PASSED[@]}
TOTAL_FAILED=$(( ${#FAILED[@]} + ${#TIMEOUTED[@]} ))

echo "Total : $TOTAL tests, $TOTAL_SUCCESS reussis."

if [ "$TOTAL_FAILED" -gt 0 ]; then
    exit 1
else
    exit 0
fi

