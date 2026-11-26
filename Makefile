CC     = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror

lights_out: lights_out.c
	$(CC) $(CFLAGS) $< -o $@

run: lights_out
	./lights_out

clean:
	rm -f lights_out

.PHONY: run clean
