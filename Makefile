CC = gcc
EXEC = prog

all : $(EXEC)

$(EXEC) : Td1.o Td3.o main.o Td6.o Td5.o Td8.o Td7.o
	$(CC) -o $(EXEC) main.o Td1.o Td3.o Td6.o Td5.o Td8.o Td7.o


Td1.o : Td1.c
	$(CC) -o Td1.o -c Td1.c

Td3.o : Td3.c
	$(CC) -o Td3.o -c Td3.c

main.o : main.c
	$(CC) -o main.o -c main.c

Td6.o : Td6.c
	$(CC) -o Td6.o -c Td6.c

Td5.o : Td5.c
	$(CC) -o Td5.o -c Td5.c

Td7.o : Td7.c
	$(CC) -o Td7.o -c Td7.c

Td8.o : Td8.c
	$(CC) -o Td8.o -c Td8.c

clean : 
	rm -rf *.o

cleanall: clean
	rm -rf $(EXEC)

zip : 
	zip OptimisationGraphe.zip *.c *.h *.txt Makefile

cleanzip : 
	rm -rf *.zip