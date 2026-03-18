#CFLAGS = -g -Wall -Wextra -pedantic -Wno-unused-parameter
CFLAGS = -g -Wno-unused-parameter
CC = gcc

PROGRAMS = main1 main2 main3 main4 main5 main6 soutenance

.PHONY:	all clean

all: $(PROGRAMS)

soutenance: exercice1.o exercice2.o exercice3.o exercice4.o exercice5.o exercice6.o soutenance.o
main6 : exercice1.o exercice2.o exercice3.o exercice4.o exercice5.o exercice6.o main6.o
	$(CC) -o $@ $(CFLAGS) $^
	
main5: exercice1.o exercice2.o exercice3.o exercice4.o exercice5.o main5.o
	$(CC) -o $@ $(CFLAGS) $^
	
main4: exercice1.o exercice2.o exercice3.o exercice4.o main4.o
	$(CC) -o $@ $(CFLAGS) $^
	
main3: 	exercice1.o exercice2.o exercice3.o main3.o
	$(CC) -o $@ $(CFLAGS) $^
	
main2: exercice1.o exercice2.o main2.o
	$(CC) -o $@ $(CFLAGS) $^
	
main1: exercice1.o main1.o
	$(CC) -o $@ $(CFLAGS) $^

exercice1.o: exercice1.c
	gcc $(CFLAGS) -c exercice1.c

exercice2.o: exercice2.c
	gcc $(CFLAGS) -c exercice2.c

exercice3.o: exercice3.c
	gcc $(CFLAGS) -c exercice3.c

exercice4.o: exercice4.c
	gcc $(CFLAGS) -c exercice4.c

exercice5.o: exercice5.c
	gcc $(CFLAGS) -c exercice5.c
	
exercice6.o: exercice6.c
	gcc $(CFLAGS) -c exercice6.c

main1.o: main1.c
	gcc $(CFLAGS) -c main1.c

main2.o : main2.c
	gcc $(CFLAGS) -c main2.c
	
main3.o : main3.c
	gcc $(CFLAGS) -c main3.c
	
main4.o : main4.c
	gcc $(CFLAGS) -c main4.c
	
main5.o : main5.c
	gcc $(CFLAGS) -c main5.c
	
main6.o : main6.c
	gcc $(CFLAGS) -c main6.c

soutenance.o : soutenance.c
	gcc $(CFLAGS) -c soutenance.c
clean:
	rm -f *.o *~ $(PROGRAMS)
