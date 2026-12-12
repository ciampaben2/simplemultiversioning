cppcompiler = clang++ -std=c++20 -Wall -Wextra -Wpedantic -O2 -flto -pipe -fuse-ld=lld 

smv.exe: build/main.o build/fileio.o build/configparse.o build/compile.o build/classes.o build/filegen.o makefile
	$(cppcompiler) build/*.o -o smv.exe -lws2_32 -lboost_filesystem-mt

build/main.o: src/main.cpp include/*.hpp makefile
	$(cppcompiler) src/main.cpp -c -o build/main.o

build/fileio.o: src/fileio.cpp include/*.hpp makefile
	$(cppcompiler) src/fileio.cpp -c -o build/fileio.o

build/configparse.o: src/configparse.cpp include/*.hpp makefile
	$(cppcompiler) src/configparse.cpp -c -o build/configparse.o

build/compile.o: src/compile.cpp include/*.hpp makefile
	$(cppcompiler) src/compile.cpp -c -o build/compile.o

build/classes.o: src/classes.cpp include/*.hpp makefile
	$(cppcompiler) src/classes.cpp -c -o build/classes.o

build/filegen.o: src/filegen.cpp include/*.hpp makefile
	$(cppcompiler) src/filegen.cpp -c -o build/filegen.o