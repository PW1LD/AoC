#!/bin/bash

FILENAME="$1"
REALDATA="$2"

# Compile
g++ -g -Wall -std=c++20 "$FILENAME.cpp" \
    ../general/General.cpp \
    ../general/Debug.cpp \
    -I../general \
    -o "$FILENAME"

# Stop if compilation failed
if [ $? -ne 0 ]; then
    echo "Compilation failed!"
    exit 1
fi

# Run real input unless "test" was specified
if [ "$REALDATA" != "test" ]; then
    echo "Real"
    ./"$FILENAME" < "input/$FILENAME/$FILENAME.txt"
    echo
fi

# Run input/<FILENAME>/<FILENAME>_test.txt and input/<FILENAME>/<FILENAME>_test_*.txt unless "real" was specified
if [ "$REALDATA" != "real" ]; then
    echo "Test"
    shopt -s nullglob
    for TESTFILE in input/"$FILENAME"/"${FILENAME}"_test.txt input/"$FILENAME"/"${FILENAME}"_test_*.txt; do
        [ -f "$TESTFILE" ] || continue
        echo "-- $TESTFILE"
        cat "$TESTFILE"
        echo
        echo "--------------------------------------------------------------------------------------------------------"
        echo
        ./"$FILENAME" < "$TESTFILE"
        echo
    done
    shopt -u nullglob
fi
