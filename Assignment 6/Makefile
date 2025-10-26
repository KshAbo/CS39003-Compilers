all: ctype.y ctype.l main.c
	yacc -d ctype.y
	lex ctype.l
	gcc main.c

run: all
	./a.out input.txt

clean:
	-rm -f a.out lex.yy.c y.tab.c y.tab.h
