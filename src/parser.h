#ifndef PARSER_H
#define PARSER_H

#define MAX_OPERANDS  4
#define MAX_TOKEN_LEN 64

typedef struct {
    char label   [MAX_TOKEN_LEN];   /* may be empty string */
    char mnemonic[MAX_TOKEN_LEN];   /* may be empty string (blank / comment line) */
    char operands[MAX_OPERANDS][MAX_TOKEN_LEN];
    int  num_operands;
} ParsedLine;

/* Parse a single assembly source line into a ParsedLine.
   Returns 0 on success, -1 on fatal parse error. */
int parse_line(const char *line, ParsedLine *out);

#endif /* PARSER_H */
