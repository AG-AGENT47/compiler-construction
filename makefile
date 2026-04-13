stage1exe : driver.o lexer.o setADT.o fileReader.o stackADT.o parser.o 
	gcc -o stage1exe driver.o lexer.o setADT.o fileReader.o stackADT.o parser.o 
driver.o : driver.c
	gcc -c driver.c
lexer.o : lexer.c
	gcc -c lexer.c
setADT.o : setADT.c
	gcc -c setADT.c
fileReader.o : fileReader.c
	gcc -c fileReader.c
stackADT.o : stackADT.c
	gcc -c stackADT.c
parser.o : parser.c
	gcc -c parser.c
clean :
	rm stage1exe driver.o lexer.o setADT.o fileReader.o stackADT.o parser.o 