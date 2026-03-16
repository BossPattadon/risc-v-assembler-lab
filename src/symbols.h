#ifndef SYMBOLS_H
#define SYMBOLS_H

#define MAX_SYMBOLS 256
#define MAX_LABEL_LEN 64

typedef struct {
    char  name[MAX_LABEL_LEN];
    int   address; /* byte address of the label */
} Symbol;

/* Initialise the symbol table (must be called before use). */
void symbols_init(void);

/* Add a label with its address. Returns 0 on success, -1 if duplicate. */
int  symbols_add(const char *name, int address);

/* Look up a label. Returns address on success, -1 if not found. */
int  symbols_find(const char *name);

/* Return the number of symbols stored. */
int  symbols_count(void);

#endif /* SYMBOLS_H */
