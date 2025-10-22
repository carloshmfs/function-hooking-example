CXX=clang++

all: lib/libtest.so src/program

lib/libtest.so: lib/libtest.o
	$(CXX) -shared -o lib/libtest.so lib/libtest.o

lib/libtest.o: lib/Test.cpp
	$(CXX) -fPIC -c -o lib/libtest.o lib/Test.cpp

src/program: src/program.o
	$(CXX) -o src/program src/program.o

src/program.o: src/program.cpp
	$(CXX) -c -o src/program.o src/program.cpp

clean:
	rm -f src/program lib/libtest.so lib/libtest.o
