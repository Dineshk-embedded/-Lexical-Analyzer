VAR = $(patsubst %.c,%.o,$(filter-out test.c,$(wildcard *.c)))
CFLAGS = -Wall -Wextra

lexer : $(VAR)
	gcc -o $@ $^

$(VAR) : lexer.h

clean :
	rm -f *.o lexer a.out

.PHONY : clean