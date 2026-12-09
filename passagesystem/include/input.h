#ifndef INPUT_H
#define INPUT_H
#include <stddef.h>

// Returns 1 on successful input, 0 on EOF, and -1 if the line is too long
int input_read_line(const char *prompt, char *buffer, size_t buffer_size);

// Returns 1 if an integer within the specified range is read, otherwise 0 on EOF
int input_read_int(const char *prompt, int minimum, int maximum, int *value);

// Reads a card number consisting of 1-20 digits
int input_read_card_number(char *buffer, size_t buffer_size);

#endif
