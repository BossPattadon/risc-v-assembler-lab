#include "parser.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* ---- helpers ---- */

/* Skip leading whitespace */
static const char *skip_ws(const char *p)
{
    while (*p && isspace((unsigned char)*p)) p++;
    return p;
}

/* Copy token characters (non-whitespace, non-comma, non-colon, non-comment)
   into buf (max len-1 chars), return pointer past the token. */
static const char *read_token(const char *p, char *buf, size_t len,
                               const char *stop_chars)
{
    size_t i = 0;
    while (*p && !isspace((unsigned char)*p)) {
        if (strchr(stop_chars, *p)) break;
        if (*p == '#' || *p == ';') break;  /* comment */
        if (i < len - 1) buf[i++] = *p;
        p++;
    }
    buf[i] = '\0';
    return p;
}

/*
 * parse_line - parse one assembly source line.
 *
 * Grammar (simplified):
 *   line  ::= [label ':'] [mnemonic [operand (',' operand)*]] [comment]
 *   comment ::= '#' ...  |  ';' ...
 *
 * Returns 0 on success, -1 on error.
 */
int parse_line(const char *line, ParsedLine *out)
{
    if (!line || !out) return -1;

    /* Initialise output */
    out->label[0]    = '\0';
    out->mnemonic[0] = '\0';
    out->num_operands = 0;
    for (int i = 0; i < MAX_OPERANDS; i++)
        out->operands[i][0] = '\0';

    const char *p = skip_ws(line);

    /* Empty line or comment */
    if (*p == '\0' || *p == '#' || *p == ';') return 0;

    /* Read the first token — could be "label:" or a mnemonic */
    char tok[MAX_TOKEN_LEN];
    p = read_token(p, tok, sizeof(tok), ":,");

    if (*p == ':') {
        /* It was a label */
        strncpy(out->label, tok, MAX_TOKEN_LEN - 1);
        out->label[MAX_TOKEN_LEN - 1] = '\0';
        p++;                /* skip ':' */
        p = skip_ws(p);
        if (*p == '\0' || *p == '#' || *p == ';') return 0; /* label-only line */
        /* Now read mnemonic */
        p = read_token(p, tok, sizeof(tok), ":,");
    }

    /* tok now holds the mnemonic (possibly converted to lower case) */
    /* Convert mnemonic to lower case for case-insensitive matching */
    for (int i = 0; tok[i]; i++)
        tok[i] = (char)tolower((unsigned char)tok[i]);

    strncpy(out->mnemonic, tok, MAX_TOKEN_LEN - 1);
    out->mnemonic[MAX_TOKEN_LEN - 1] = '\0';

    /* Parse operands */
    while (out->num_operands < MAX_OPERANDS) {
        p = skip_ws(p);
        if (*p == '\0' || *p == '#' || *p == ';') break;
        if (*p == ',') { p++; continue; }    /* skip comma separators */

        char op[MAX_TOKEN_LEN];
        p = read_token(p, op, sizeof(op), ",");
        if (op[0] == '\0') break;

        /* Handle load/store offset(base) by splitting into imm and reg */
        /* e.g. "12(x5)"  ->  operands[n]="12", operands[n+1]="x5" */
        char *paren = strchr(op, '(');
        if (paren && op[strlen(op)-1] == ')') {
            *paren = '\0';
            /* offset part */
            if (out->num_operands < MAX_OPERANDS) {
                strncpy(out->operands[out->num_operands], op, MAX_TOKEN_LEN-1);
                out->operands[out->num_operands][MAX_TOKEN_LEN-1] = '\0';
                out->num_operands++;
            }
            /* base register part: strip trailing ')' */
            char base[MAX_TOKEN_LEN];
            strncpy(base, paren + 1, MAX_TOKEN_LEN - 1);
            base[MAX_TOKEN_LEN - 1] = '\0';
            size_t blen = strlen(base);
            if (blen > 0 && base[blen-1] == ')') base[blen-1] = '\0';
            if (out->num_operands < MAX_OPERANDS) {
                strncpy(out->operands[out->num_operands], base, MAX_TOKEN_LEN-1);
                out->operands[out->num_operands][MAX_TOKEN_LEN-1] = '\0';
                out->num_operands++;
            }
        } else {
            strncpy(out->operands[out->num_operands], op, MAX_TOKEN_LEN-1);
            out->operands[out->num_operands][MAX_TOKEN_LEN-1] = '\0';
            out->num_operands++;
        }
    }

    return 0;
}
