#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 20000

int is_word_char(char c) {
    return (isalpha(c) || c == '-');
}

void process_text(FILE *input, FILE *output) {
    int W = 0, W_in_S = 0, W_in_P = 0, S = 0, P = 0;
    bool in_word = false, last_was_hyphen = false, last_was_enter = false;
    char c;
    while ((c = getc(input)) != EOF) {
        if (c == '\r') continue;
        if (!isspace(c)) last_was_enter = false;
        if (is_word_char(c)) {
            if (!in_word) {
                W++;
                W_in_S++;
                W_in_P++;
                in_word = true;
            }
            if (c == '-') {
                last_was_hyphen = true;
            } else {
                last_was_hyphen = false;
            }
        } else if (c == ' ') {
            if (!last_was_hyphen) {
                in_word = false;
            }
        } else if (c == '.') {
            if (W_in_S != 0) S++;
            W_in_S = 0;
            in_word = false;
            last_was_hyphen = false;
        } else if (c == '\n') {
            if (!last_was_hyphen) {
                in_word = false;
            }
            if (last_was_enter) {
                if (W_in_P != 0) P++;
                W_in_P = 0;
            }
            last_was_enter = true;
        }
    }
    if (W_in_P != 0) P++;
    fprintf(output, "%d %d %d", W, S, P);
}

int main(void) {
    FILE* input = fopen("input.txt", "r");
    if (input == NULL) {
        perror("Error opening input file");
        return 1;
    }

    FILE* output = fopen("output.txt", "w");
    if (output == NULL) {
        perror("Error opening output file");
        return 1;
    }

    process_text(input, output);

    fclose(input);
    fclose(output);

    return 0;
}