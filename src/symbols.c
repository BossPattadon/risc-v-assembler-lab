#include "symbols.h"
#include <stdio.h>
#include <string.h>

static Symbol table[MAX_SYMBOLS];
static int    count = 0;

void symbols_init(void)
{
    count = 0;
}

int symbols_add(const char *name, int address)
{
    /* Duplicate check */
    if (symbols_find(name) >= 0) {
        fprintf(stderr, "Error: duplicate label '%s'\n", name);
        return -1;
    }
    if (count >= MAX_SYMBOLS) {
        fprintf(stderr, "Error: symbol table full\n");
        return -1;
    }
    strncpy(table[count].name, name, MAX_LABEL_LEN - 1);
    table[count].name[MAX_LABEL_LEN - 1] = '\0';
    table[count].address = address;
    count++;
    return 0;
}

int symbols_find(const char *name)
{
    for (int i = 0; i < count; i++) {
        if (strcmp(table[i].name, name) == 0)
            return table[i].address;
    }
    return -1;
}

int symbols_count(void)
{
    return count;
}
