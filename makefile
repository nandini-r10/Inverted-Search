inverted_search.exe: main.o datavalidation.o list_func.o database.o database_u.o
	gcc -o inverted_search.exe main.o datavalidation.o list_func.o database.o database_u.o

main.o: main.c header.h
	gcc -c main.c

datavalidation.o: datavalidation.c header.h
	gcc -c datavalidation.c

list_func.o: list_func.c header.h
	gcc -c list_func.c

database.o: database.c header.h
	gcc -c database.c

database_u.o: database_u.c header.h
	gcc -c database_u.c

clean:
	rm *.exe *.o