#ifndef REGISTERS_H
#define REGISTERS_H

/* Parse a register name like "x5" or "x31" and return its number 0-31.
   Returns -1 for invalid input. */
int parse_register(const char *name);

#endif /* REGISTERS_H */
