options= -Wall -Wextra -pedantic -g

all: bonusx testbx

bonusx: bonus.o bugtree.o
	g++ bonus.o bugtree.o -o bonusx ${options}

bonus.o: bonus.cpp bonus.h bugtree.h
	g++ bonus.cpp -c ${options}

testbx: testb.o bugtree.o
	g++ testb.o bugtree.o -o testbx ${options}

testb.o: testb.cpp testb.h bugtree.h
	g++ testb.cpp -c ${options}

bugtree.o: bugtree.cpp bugtree.h
	g++ bugtree.cpp -c ${options}

clean:
	rm -f bonus.o bugtree.o bonusx testb.o testbx
