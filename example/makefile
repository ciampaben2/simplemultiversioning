cppcompiler = clang++ -std=c++20 -Wall -Wextra -Wpedantic -O2 -pipe

run: main.exe
	.\main.exe

main.exe: build/math_avx.o build/math_sse.o build/math_scalar.o build/main.o build/smv_math.o makefile
	$(cppcompiler) build/*.o -o main.exe

build/math_avx.o build/math_sse.o build/math_scalar.o &: smv.json src/math.cpp makefile
	..\smv smv.json

build/smv_math.o: src/smv_math.cpp makefile
	$(cppcompiler) src/smv_math.cpp -c -o build/smv_math.o

build/main.o: src/main.cpp makefile
	$(cppcompiler) src/main.cpp -c -o build/main.o