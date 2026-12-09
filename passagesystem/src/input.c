#include "input.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int input_read_line(const char *prompt, char *buffer, size_t buffer_size)
{
    char *newline;
    int character;

    if (buffer == NULL || buffer_size < 2U) {
        return -1;
    }

    if (prompt != NULL) {
        printf("%s", prompt);
    }

    if (fgets(buffer, (int)buffer_size, stdin) == NULL) {
        return 0;
    }

    newline = strchr(buffer, '\n');
    if (newline != NULL) {
        *newline = '\0';
    } else {
        // Check if the user entered more characters than the buffer can hold
        character = getchar();
        if (character != '\n' && character != EOF) {
            while (character != '\n' && character != EOF) {
                character = getchar();
            }
            buffer[0] = '\0';
            return -1;
        }
    }

    // Hantera aven radslut av typen CRLF
    {
        size_t length = strlen(buffer);
        if (length > 0U && buffer[length - 1U] == '\r') {
            buffer[length - 1U] = '\0';
        }
    }

    return 1;
}

int input_read_int(const char *prompt, int minimum, int maximum, int *value)
{
    char buffer[64];
    char *end_pointer;
    long parsed_value;
    int read_result;

    if (value == NULL || minimum > maximum) {
        return 0;
    }

    for (;;) {
        read_result = input_read_line(prompt, buffer, sizeof buffer);
        if (read_result == 0) {
            return 0;
        }
        if (read_result == -1) {
            printf("Input is too long. Please try again\n");
            continue;
        }

        errno = 0;
        end_pointer = NULL;
        parsed_value = strtol(buffer, &end_pointer, 10);

        if (buffer[0] == '\0' || end_pointer == buffer ||
            *end_pointer != '\0' || errno == ERANGE ||
            parsed_value < (long)minimum ||
            parsed_value > (long)maximum) {
            printf("Invalid input. Please enter an integer between %d and %d.\n",
                   minimum, maximum);
            continue;
        }

        *value = (int)parsed_value;
        return 1;
    }
}

int input_read_card_number(char *buffer, size_t buffer_size)
{
    size_t index;
    int read_result;

    for (;;) {
        read_result = input_read_line("Enter card number (1-20 digits): ",
                                      buffer, buffer_size);
        if (read_result == 0) {
            return 0;
        }
        if (read_result == -1) {
            printf("Card number is too long. Please try again\n");
            continue;
        }

        if (buffer[0] == '\0') {
            printf("Card number cannot be empty\n");
            continue;
        }

        for (index = 0U; buffer[index] != '\0'; index++) {
            if (isdigit((unsigned char)buffer[index]) == 0) {
                break;
            }
        }

        if (buffer[index] != '\0') {
            printf("Card number can only contain digits\n");
            continue;
        }

        return 1;
    }
}
