options= -Wall -Wextra -pedantic -g

all: lab1x test1x

lab1x: lab1.o ranking.o
	g++ lab1.o ranking.o -o lab1x ${options}

test1x: test1.o ranking.o
	g++ test1.o ranking.o -o test1x ${options}

lab1.o: lab1.cpp lab1.h ranking.h
	g++ lab1.cpp -c ${options}

test1.o: test1.cpp test1.h ranking.h
	g++ test1.cpp -c ${options}

ranking.o: ranking.cpp ranking.h
	g++ ranking.cpp -c ${options}

clean:
	rm -f lab1.o test1.o ranking.o lab1x test1x

