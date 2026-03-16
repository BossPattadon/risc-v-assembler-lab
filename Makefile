CC      = gcc
CFLAGS  = -Wall -Wextra -Isrc

# All source files (excluding main.c for unit test builds)
LIB_SRC = src/assembler.c src/parser.c src/registers.c \
           src/instr_table.c src/symbols.c src/encode.c

# Full assembler binary
SRC = src/main.c $(LIB_SRC)

.PHONY: all assembler tests clean \
        test_registers test_parser test_instr_table \
        test_symbols test_encode test_assembler

# Default: build the assembler
all: assembler

assembler:
	$(CC) $(CFLAGS) $(SRC) -o assembler

# ---- Individual unit-test targets ----

test_registers:
	$(CC) $(CFLAGS) tests/test_registers.c src/registers.c -o test_registers
	./test_registers

test_parser:
	$(CC) $(CFLAGS) tests/test_parser.c src/parser.c -o test_parser
	./test_parser

test_instr_table:
	$(CC) $(CFLAGS) tests/test_instr_table.c src/instr_table.c -o test_instr_table
	./test_instr_table

test_symbols:
	$(CC) $(CFLAGS) tests/test_symbols.c src/symbols.c -o test_symbols
	./test_symbols

test_encode:
	$(CC) $(CFLAGS) tests/test_encode.c src/encode.c -o test_encode
	./test_encode

test_assembler:
	$(CC) $(CFLAGS) tests/test_assembler.c $(LIB_SRC) -o test_assembler
	./test_assembler

# Run all tests
tests: test_registers test_parser test_instr_table test_symbols test_encode test_assembler

clean:
	rm -f assembler test_registers test_parser test_instr_table \
	      test_symbols test_encode test_assembler \
	      _tmp_test.s _tmp_test.hex *.hex
