
CC      = gcc
CFLAGS  = -Wall -g -I.
LDFLAGS =
LDLIBS  = -lm

FLEX    = flex
BISON   = bison
TARGET  = my-lisp

SRC = parser.tab.c lexer.c \
      ast.c sym_table.c types.c typecheck.c \
      errors.c environment.c eval.c \
	  print.c \
      $(wildcard eval_op/*.c)

OBJS = $(SRC:.c=.o)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

parser.tab.c parser.tab.h &: parser.y errors.h
	$(BISON) -d -o parser.tab.c parser.y

lexer.c: lexer.l parser.tab.h errors.h
	$(FLEX) -o lexer.c lexer.l

parser.tab.o: parser.tab.h

lexer.o: parser.tab.h

print.o: sym_table.h environment.h 

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

run-strict: $(TARGET)
	./$(TARGET) --non-coerce

clean:
	rm -f $(OBJS) $(TARGET)
	rm -f parser.tab.c parser.tab.h lexer.c
	rm -f eval_op/*.o
