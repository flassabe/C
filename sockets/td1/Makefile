CC=gcc

%.o: %.c %.h
	$(CC) -c $< -o $@
	
program: program.c getaddress.o
	$(CC) program.c -o program getaddress.o
