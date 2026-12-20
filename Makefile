carRegistry: main.o file.o
	gcc $^ -o carRegistry  

main.o: main.c main.h file.h
	gcc -c $< -o main.o

file.o: file.c file.h main.h
	gcc -c $< -o file.o

clean: 
	rm -f main.o file.o carRegistry
