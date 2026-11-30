CC = gcc
CFLAGS = -Wall -Wextra -Werror -pedantic -std=gnu89 -g

all: stack_example aliasing_example heap_example

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f stack_example aliasing_example heap_example
