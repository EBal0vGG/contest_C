#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>

void process_text(FILE* input, FILE* output) {
    int words = 0, sentences = 0, paragraphs = 0;
    bool in_word = false, last_char_was_hyphen = false;
    int ch;

    while ((ch = getc(input)) != EOF) {
        if (isspace(ch)) {
            if (in_word) {
                words++;
                in_word = false;
            }
            if (last_char_was_hyphen) {
                last_char_was_hyphen = false;
            }
            if (ch == '\n') {
                while ((ch = getc(input)) == '\n');
                ungetc(ch, input);
                paragraphs++;
            }
        } else if (isalpha(ch)) {
            if (!in_word) {
                in_word = true;
            }
        } else if (ch == '.') {
            sentences++;
            words += in_word;
            in_word = false;
        } else if (ch == '-') {
            last_char_was_hyphen = true;
        }
    }

    if (in_word) {
        words++;
    }

    fprintf(output, "%d %d %d", words, sentences, paragraphs);
}

int main() {
    FILE* input = fopen("input_1.txt", "r");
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