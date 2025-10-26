all: parser.y lexer.l main.c
	yacc -d parser.y
	lex lexer.l
	gcc main.c

run: all
	./a.out input.txt

clean:
	-rm -f a.out lex.yy.c y.tab.c y.tab.h