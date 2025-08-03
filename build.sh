g++ -finput-charset=UTF-8 -fexec-charset=UTF-8 -lfmt ./SCE-UNIVERSE/*.cpp -o ./SCE-UNIVERSE/build/Debug/main.o 'pkg-config --cflags gtk+-3.0' -std=c++20
cd ./SCE-UNIVERSE/build/Debug/
./main.o
cd ../../..