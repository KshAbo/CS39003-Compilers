all:
	flex lexer.l
	g++ -g SLRparser.cpp

clean:
	rm lex.yy.c
	rm a.out

run:
	gdb -tui ./a.out
