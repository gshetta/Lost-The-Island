# Build
cmake -S . -B build-final -G "Visual Studio 17 2022" -A x64
cmake --build build-final --config Debug --target LostIsland

# Run
.\build-final\Debug\LostIsland.exe


