# This script is used to build the project.

# if the build folder does not exist, create it
if [ ! -d "build" ]; then
  mkdir build
fi

# compile the main program
cmake -S . -B build
cd build
make
