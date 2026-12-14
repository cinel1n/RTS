cmake -S . -B build-Debug   -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake -S . -B build-Release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-Debug
cmake --build build-Release

./build-Debug/lab1/p1
./build-Release/lab1/p1

