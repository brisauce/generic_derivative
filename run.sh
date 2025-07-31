#! /usr/bin/sh

LONG_STRING="THIS_IS_A_VERY_VERY_VERY_VERY_VERY_LONG_STRING"
PROGRAM_NAME="generic_derivative"
ITERATIONS="7"

run_program () {
  ./$PROGRAM_NAME $ITERATIONS --complex
}

if [ ! -d build ]; then
  echo "Build directory not found. Please run configure.sh to generate build files."
  # general error code when exiting shell script, according to stack overflow
  exit 1
fi

cd build

if [ -e $PROGRAM_NAME ]; then
  run_program
else
  echo "$PROGRAM_NAME not found. Please run build.sh."
fi

