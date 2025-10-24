rm -rf ./build 2> /dev/null
mkdir ./build 2> /dev/null
cd ./build
cmake ..
cmake --build .
./Labirynt $1 $2