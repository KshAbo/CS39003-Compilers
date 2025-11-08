all: ctype.y basiccodegen.l main.c
	yacc -d ctype.y
	lex basiccodegen.l
	gcc main.c

run: all
	./a.out input.txt

clean:
	-rm -f a.out lex.yy.c y.tab.c y.tab.h
