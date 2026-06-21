#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

/*
 * Print an error message to stderr and exit with status code 1.
 */
void error_exit(const char *message) {
    fprintf(stderr, "%s\n", message);
    exit(1);
}

int main(int argc, char *argv[]) {
    FILE *input = stdin;
    FILE *output = stdout;

    char **lines = NULL;
    char *line = NULL;
    size_t line_capacity = 0;
    ssize_t line_length;

    size_t count = 0;
    size_t capacity = 0;

    if (argc > 3) {
        error_exit("usage: reverse <input> <output>");
    }

    if (argc >= 2) {
        input = fopen(argv[1], "r");
        if (input == NULL) {
            fprintf(stderr, "reverse: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
    }

    if (argc == 3) {
        if (strcmp(argv[1], argv[2]) == 0) {
            error_exit("reverse: input and output file must differ");
        }

        output = fopen(argv[2], "w");
        if (output == NULL) {
            fprintf(stderr, "reverse: cannot open file '%s'\n", argv[2]);
            exit(1);
        }
    }

    /*
     * Read all lines dynamically into memory.
     */
    while ((line_length = getline(&line, &line_capacity, input)) != -1) {
        if (count == capacity) {
            capacity = capacity == 0 ? 10 : capacity * 2;

            char **new_lines = realloc(lines, capacity * sizeof(char *));
            if (new_lines == NULL) {
                error_exit("malloc failed");
            }

            lines = new_lines;
        }

        lines[count] = malloc((size_t)line_length + 1);
        if (lines[count] == NULL) {
            error_exit("malloc failed");
        }

        strcpy(lines[count], line);
        count++;
    }

    /*
     * Print lines in reverse order.
     */
    for (size_t i = count; i > 0; i--) {
        fprintf(output, "%s", lines[i - 1]);
        free(lines[i - 1]);
    }

    free(lines);
    free(line);

    if (input != stdin) {
        fclose(input);
    }

    if (output != stdout) {
        fclose(output);
    }

    return 0;
}