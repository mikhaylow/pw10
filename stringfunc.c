#include <stdio.h>
#include "stringfunc.h"

/*
 * преобразование входного потока данных в массив
 */
int text_to_array(char *buf)
{
    if (buf == NULL)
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
        return -1;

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
        return -1;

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
int str_len(char *str)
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

/*
 * проверка буквы на регистр
 */
static int is_capital_letter(char ch)
{
    unsigned c = (unsigned char)ch;

    if (c >= 0xE0 || c == 0xB3)
        return 1;

    return 0;
}

/*
 * пропуск разделителей в тексте
 */
static int is_separator(char ch)
{
    return (ch == ' ' || ch == '\t' || ch == '\n');
}

/*
 * поиск двух соседних базовых слов
 * начинающихся с заглавной буквы
 */
int find_capitalized_pairs(char *buf, char *first_word, char *second_word)
{
    if (buf == NULL || first_word == NULL || second_word == NULL)
        return -1;

    int pairs = 0;
    int prev_word_cap = 0;
    int prev_start = -1;

    for (int i = 0; buf[i] != '\0'; i++)
    {
        if (is_separator(buf[i]))
            continue;

        int curr_start = i;
        int curr_word_cap = is_capital_letter(buf[i]);

        if (curr_word_cap && prev_word_cap)
        {
            pairs++;

            if (pairs == 1)
            {
                int k = 0;
                for (int j = prev_start; buf[j] != '\0' && !is_separator(buf[j]); j++)
                {
                    first_word[k++] = buf[j];
                }
                first_word[k] = '\0';

                k = 0;
                for (int j = curr_start; buf[j] != '\0' && !is_separator(buf[j]); j++)
                {
                    second_word[k++] = buf[j];
                }
                second_word[k] = '\0';
            }
        }

        prev_word_cap = curr_word_cap;
        prev_start = curr_start;

        while (buf[i] != '\0' && !is_separator(buf[i]))
            i++;

        if (buf[i] == '\0')
            break;
    }

    return pairs;
}

// проверка на гласную
static int is_vowel(char ch)
{
    unsigned char c = (unsigned char)ch;
    return (
        c == 0xC1 || c == 0xC5 || c == 0xA3 || c == 0xC9 || c == 0xCF ||
        c == 0xD5 || c == 0xD9 || c == 0xDC || c == 0xC0 || c == 0xD1 ||
        c == 0xE1 || c == 0xE5 || c == 0xB3 || c == 0xE9 || c == 0xEF ||
        c == 0xF5 || c == 0xF9 || c == 0xFC || c == 0xE0 || c == 0xF1);
}

/*
 * после каждой гласной буквы добавляется "с"
 * и повторяется гласная буква
 */
int insert_after_vowel(char *buf, char *new_buf)
{
    if (buf == NULL || new_buf == NULL)
        return -1; // stderr

    int j = 0;

    for (int i = 0; buf[i] != '\0'; i++)
    {
        new_buf[j++] = buf[i];

        if (is_vowel(buf[i]))
        {
            new_buf[j++] = (char)0xD3;
            new_buf[j++] = buf[i];
        }
    }

    new_buf[j] = '\0';

    return 0;
}

/*
 * сравнение строк
 */
int str_equal(char *s1, char *s2)
{
    if (s1 == NULL || s2 == NULL)
        return 0;

    int i;
    for (i = 0; s1[i] != '\0' && s2[i] != '\0'; i++)
    {
        if (s1[i] != s2[i])
            return 0;
    }

    if (s1[i] == '\0' && s2[i] == '\0')
        return 1;

    return 0;
}

/*
 * вспомогательное сообщение
 */
void help_message()
{
    printf("./main <маршрут> [параметр] < input > output\n");
}