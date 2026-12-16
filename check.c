// Regression tests for reads and writes outside the buffers.
// Run with `make check`, which builds this file with sanitizers.
#define IDL_PARSER_IMPLEMENTATION
#include "idlparser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Parse a copy of exactly len bytes without a terminating NUL, so the
// sanitizer reports any access past the end of the input.
static int parse_exact(const char *data, unsigned int len) {
	char *buf = malloc(len ? len : 1);
	if (!buf) {
		return -1;
	}
	memcpy(buf, data, len);
	IDL idl;
	int n = parse_idl(&idl, buf, len);
	free_idl(&idl);
	free(buf);
	return n;
}

static int check(const char *name, int got, int expected) {
	printf("%s: %s\n", got == expected ? "ok" : "FAILED", name);
	return got == expected ? 0 : 1;
}

int main(void) {
	int failed = 0;
	// Fields without the AAMVA header filled the element array completely.
	failed += check("one field without header",
			parse_exact("DAAx", 4), 1);
	failed += check("two fields without header",
			parse_exact("DAAx\rDAAy", 9), 2);
	failed += check("three fields without header",
			parse_exact("DAAx\nDAAy\nDAAz", 14), 3);
	// White space only made the parser read one byte past the end.
	failed += check("white space only",
			parse_exact(" \n\t\r", 4), 0);
	// The value of a field was copied to the stack.
	{
		unsigned int len = 16 * 1024 * 1024;
		char *big = malloc(len);
		if (!big) {
			return 1;
		}
		memcpy(big, "DAA", 3);
		memset(big + 3, 'x', len - 3);
		failed += check("very long field", parse_exact(big, len), 1);
		free(big);
	}
	return failed ? 1 : 0;
}
