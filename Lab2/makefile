options= -Wall -Wextra -pedantic -g

all: lab2x test2x

lab2x: lab2.o ranking.o
	g++ lab2.o ranking.o -o lab2x ${options}

test2x: test2.o ranking.o
	g++ test2.o ranking.o -o test2x ${options}

lab2.o: lab2.cpp lab2.h ranking.h
	g++ lab2.cpp -c ${options}

test2.o: test2.cpp test2.h ranking.h
	g++ test2.cpp -c ${options}

ranking.o: ranking.cpp ranking.h
	g++ ranking.cpp -c ${options}

clean:
	rm -f lab2.o test2.o ranking.o lab2x test2x
