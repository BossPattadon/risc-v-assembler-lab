#include "assembler.h"
#include <stdio.h>
#include <string.h>

static void print_usage(const char *prog)
{
    fprintf(stderr, "Usage: %s <input.s> [output.hex]\n", prog);
    fprintf(stderr, "  If output file is omitted, hex is printed to stdout.\n");
}

int main(int argc, char *argv[])
{
    if (argc < 2 || argc > 3) {
        print_usage(argv[0]);
        return 1;
    }

    const char *input  = argv[1];
    const char *output = (argc == 3) ? argv[2] : NULL;

    int result = assemble_file(input, output);
    if (result != 0) {
        fprintf(stderr, "Assembly failed.\n");
        return 1;
    }
    return 0;
}
