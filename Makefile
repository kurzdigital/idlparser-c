BIN = parser
OBJECTS = main.o
CFLAGS = -O2 -Wall -Wextra -pedantic -std=c99

%.o: %.c %.h
	$(CC) $(CFLAGS) -c -o $@ $<

test: $(BIN)
	for F in samples/*.idl; do ./$(BIN) < "$$F" | diff - "$${F%.*}.txt"; done

$(BIN): $(OBJECTS) idlparser.h
	$(CC) -o $@ $(OBJECTS)

check: test
	$(CC) $(CFLAGS) -g -fsanitize=address,undefined -fno-sanitize-recover=all \
		-fno-omit-frame-pointer -o $@ check.c
	./check

clean:
	rm -f *.o $(BIN) check
