/* ENCODING: KOI8-R */

#include <stdio.h>
#include "stringfunc.h"
#define ERR_OK 0
#define ERR_INPUT_READ 1
#define ERR_INVALID_ARGS 2
#define ERR_INVALID_PARAM 3
#define ERR_ROUTE_NOT_ALLOWED 4

char text_buf[1024];

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Передано меньше 2 аргументов командной строки\n");
        help_message();
        return ERR_INVALID_ARGS;
    }

    if (str_equal(argv[1], "1"))
    {
        text_to_array(text_buf);
        printf("command: ./main 1 < input.txt > output.txt\n");
        printf("%s\n", text_buf);

        return ERR_OK;
    }
    else if (str_equal(argv[1], "2"))
    {
        if (argc < 3)
        {
            fprintf(stderr, "Передано меньше 3 аргументов командной строки\n");
            help_message();
            return ERR_INVALID_ARGS;
        }

        text_to_array(text_buf);

        int word_count = count_word(text_buf, argv[2]);

        printf("command: ./main 2 %s < input.txt > output.txt\n", argv[2]);
        printf("Слово %s встречается в тексте: %d раз\n", argv[2], word_count);

        return ERR_OK;
    }
    else if (str_equal(argv[1], "3"))
    {
        text_to_array(text_buf);

        char first_word[24] = {0};
        char second_word[24] = {0};

        int pairs = find_capitalized_pairs(text_buf, first_word, second_word);

        if (pairs)
        {
            printf("command: ./main 3 < input.txt > output.txt\n");
            printf("Найдено пар базовых слов с заглавной буквы: %d\nСлово 1: %s\nСлово 2: %s\n", pairs, first_word, second_word);
        }

        return ERR_OK;
    }

    else if (str_equal(argv[1], "4"))
    {
        text_to_array(text_buf);

        int len = str_len(text_buf);

        char new_buf[len * 3];

        insert_after_vowel(text_buf, new_buf);

        printf("command: ./main 4 < input.txt > output.txt\n");
        printf("%s\n", new_buf);
    }
    else
    {
        fprintf(stderr, "Такой аргумент командной строки не поддерживается");
        return ERR_ROUTE_NOT_ALLOWED;
    }

    return ERR_OK;
}
