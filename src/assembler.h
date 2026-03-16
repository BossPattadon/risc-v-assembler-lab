#ifndef ASSEMBLER_H
#define ASSEMBLER_H

/* Assemble the file at `input_path` and write hex machine code to
   `output_path`.  If output_path is NULL, print to stdout.
   Returns 0 on success, non-zero on error. */
int assemble_file(const char *input_path, const char *output_path);

#endif /* ASSEMBLER_H */
