CC = gcc

all: program run

program: proje1.o proje1main.o
	$(CC) proje1.o proje1main.o -o program.exe

proje1.o: proje1.c proje1.h
	$(CC) -c proje1.c

proje1main.o: proje1main.c proje1.h
	$(CC) -c proje1main.c

run:
	program.exe

clean:
	del /F /Q *.o program.exe	

