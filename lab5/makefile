options= -Wall -Wextra -pedantic -g

all: lab5x test5x

lab5x: lab5.o bugtree.o
	g++ lab5.o bugtree.o -o lab5x ${options}

lab5.o: lab5.cpp lab5.h bugtree.h
	g++ lab5.cpp -c ${options}

test5x: test5.o bugtree.o
	g++ test5.o bugtree.o -o test5x ${options}

test5.o: test5.cpp test5.h bugtree.h
	g++ test5.cpp -c ${options}

bugtree.o: bugtree.cpp bugtree.h
	g++ bugtree.cpp -c ${options}

clean:
	rm -f lab5.o bugtree.o lab5x test5.o test5x
