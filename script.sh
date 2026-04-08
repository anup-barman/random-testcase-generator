#!/bin/bash

# Configuration
NUM_TESTS=10          # Change this to the number of test cases you want
GEN_FILE="gen.cpp"    # Name of your generator file
SOL_FILE="sol.cpp"    # Name of your solution file
TEST_DIR="random"     # Name of the output folder

echo "Compiling C++ files..."
g++ -O3 "$GEN_FILE" -o gen
if [ $? -ne 0 ]; then
    echo "Error: Failed to compile $GEN_FILE"
    exit 1
fi

g++ -O3 "$SOL_FILE" -o sol
if [ $? -ne 0 ]; then
    echo "Error: Failed to compile $SOL_FILE"
    exit 1
fi

mkdir -p "$TEST_DIR"

echo "Generating $NUM_TESTS test cases in the '$TEST_DIR' folder..."

for ((i=1; i<=NUM_TESTS; i++)); do
    ./gen > "$TEST_DIR/${i}.in"
    ./sol < "$TEST_DIR/${i}.in" > "$TEST_DIR/${i}.out"
    echo "Created ${i}.in and ${i}.out"
done

rm gen sol

echo "All done!"