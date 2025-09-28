#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 20000 // Максимальная длина строки + 1 для '\0'

// Функция для проверки, является ли символ допустимым символом слова
int is_word_char(char c) {
    return (isalpha(c) || c == '-');
}

int main() {
    FILE *input = fopen("input_1.txt", "r");
    if (!input) {
        printf("Ошибка открытия файла input.txt\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH + 1];
    int words = 0, sentences = 0, paragraphs = 0;
    int cur_sentence_w = 0, cur_paragraph_w = 0;
    int cnt_spaces = 0;
    int space_str = 0;
    int prev_space = 0;
    bool in_word = false;
    bool last_was_hyphen = false;

    while (fgets(line, sizeof(line), input)) {
        int len = strlen(line);
        if (line[len - 2] == '\r')
        {
            line[len - 2] = '\n';
            line[len - 1] = '\0';
            len--;
        }
        prev_space = space_str;
        for (int i = 0; i < len; ++i) {
            char c = line[i];

            if (isspace(c)) { // Пробел или перевод строки
                if (in_word && !last_was_hyphen) {
                    words++;
                    cur_sentence_w++;
                    cur_paragraph_w++;
                    in_word = false;
                }
                cnt_spaces++;

            } else if (c == '.') {
                sentences += cur_sentence_w > 0;
                cur_sentence_w = 0;
            } else if (is_word_char(c)) {
                if (!in_word)
                    in_word = true;

                if (c == '-' && i > 0 && isspace(line[i+1]))
                    last_was_hyphen = true;
                else
                    last_was_hyphen = false;
            }
        }

        if (cnt_spaces == len)
            space_str = 1; // строка пустая
        else
            space_str = 0;

        if (!space_str && prev_space)
        {
            paragraphs += cur_paragraph_w > 0; // Если последняя строка закончилась на \n, считаем её за абзац
            cur_paragraph_w = 0;
        }
    }

    fclose(input);

    FILE *output = fopen("output.txt", "w");
    if (!output) {
        printf("Ошибка создания файла output.txt\n");
        return 1;
    }

    fprintf(output, "%d %d %d", words, sentences, paragraphs);
    fclose(output);

    return 0;
}