#!/bin/bash

# Benchmark script for raytracer applications
# Usage: ./benchmark.sh <executable> <num_runs> [args...]
# Example: ./benchmark.sh ./build/raytracer_triangle_normal 10

if [ "$#" -lt 2 ]; then
    echo "Usage: $0 <executable> <num_runs> [args...]"
    echo "Example: $0 ./build/raytracer_triangle_normal 10"
    exit 1
fi

EXECUTABLE="$1"
NUM_RUNS="$2"
shift 2
ARGS="$@"

if [ ! -f "$EXECUTABLE" ]; then
    echo "Error: Executable '$EXECUTABLE' not found"
    exit 1
fi

if ! [[ "$NUM_RUNS" =~ ^[0-9]+$ ]] || [ "$NUM_RUNS" -lt 1 ]; then
    echo "Error: Number of runs must be a positive integer"
    exit 1
fi

echo "============================================"
echo "Benchmark: $(basename $EXECUTABLE)"
echo "Runs: $NUM_RUNS"
if [ -n "$ARGS" ]; then
    echo "Arguments: $ARGS"
fi
echo "============================================"
echo ""

TOTAL_REAL=0
TOTAL_USER=0
TOTAL_SYS=0

for i in $(seq 1 $NUM_RUNS); do
    echo "Run $i/$NUM_RUNS:"

    # Run with time and capture output
    TIME_OUTPUT=$( { /usr/bin/time -p "$EXECUTABLE" $ARGS; } 2>&1 )

    # Extract timing information (last 3 lines from time -p)
    REAL=$(echo "$TIME_OUTPUT" | grep "^real" | awk '{print $2}')
    USER=$(echo "$TIME_OUTPUT" | grep "^user" | awk '{print $2}')
    SYS=$(echo "$TIME_OUTPUT" | grep "^sys" | awk '{print $2}')

    echo "  Real: ${REAL}s  User: ${USER}s  Sys: ${SYS}s"

    # Add to totals
    TOTAL_REAL=$(echo "$TOTAL_REAL + $REAL" | bc)
    TOTAL_USER=$(echo "$TOTAL_USER + $USER" | bc)
    TOTAL_SYS=$(echo "$TOTAL_SYS + $SYS" | bc)
done

# Calculate averages
AVG_REAL=$(echo "scale=3; $TOTAL_REAL / $NUM_RUNS" | bc)
AVG_USER=$(echo "scale=3; $TOTAL_USER / $NUM_RUNS" | bc)
AVG_SYS=$(echo "scale=3; $TOTAL_SYS / $NUM_RUNS" | bc)

echo ""
echo "============================================"
echo "Summary:"
echo "============================================"
echo "Total runs: $NUM_RUNS"
echo ""
echo "Average times:"
echo "  Real: ${AVG_REAL}s"
echo "  User: ${AVG_USER}s"
echo "  Sys:  ${AVG_SYS}s"
echo "============================================"
