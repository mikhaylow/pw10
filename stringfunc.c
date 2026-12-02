#include <stdio.h>

/*
 * преобразование входного потока данных в массив
 */
int text_to_array(char *buf) // static
{
    if (buf == NULL)
        // stderr !
        return -1;

    int ch, i;
    ch = 0;
    i = 0;

    while ((ch = getchar()) != EOF)
    {
        buf[i] = ch;
        i++;
    }
    buf[i] = '\0';

    return 0;
}

/*
 * подсчёт буквы в тексте
 */
int count_letter(char *buf, char letter)
{
    if (buf == NULL)
        return -1; // stderr

    int count = 0;

    for (int i = 0; buf[i] != '\0'; i++)
    {
        if (buf[i] == letter)
            count++;
    }

    return count;
}

/*
 * подсчёт слова в тексте
 */
int count_word(char *buf, char *word)
{
    if (buf == NULL || word == NULL)
        return -1; // stderr

    int letters_count, word_len, buf_len, word_count;

    word_len = str_len(word);
    buf_len = str_len(buf);
    word_count = 0;
    letters_count = 0;

    for (int i = 0; i <= buf_len - word_len; i++)
    {
        if (i > 0 && buf[i - 1] != ' ')
            continue;

        letters_count = 0;

        for (int j = 0; j < word_len; j++)
        {
            if (buf[i + j] == word[j])
                letters_count++;
            else
                break;
        }

        if (letters_count == word_len && (buf[i + word_len] == ' ' || buf[i + word_len] == '\0'))
        {
            word_count++;
        }
    }

    return word_count;
}

/*
 * длина строки
 */
int str_len(char *str) // static
{
    if (str == NULL)
        return -1;

    int len = 0;

    for (int i = 0; str[i] != '\0'; i++)
    {
        len++;
    }

    return len;
}