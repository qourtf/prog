#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "../include/lab3.h"
#include "../include/add.h"

#define MAX_WORDS 100
#define MAX_LEN 100

//функци€ приравнивани€ заглавных и строчных букв, проверка на глассную
int is_vowely(char c) {
    c = tolower((unsigned char)c);
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}
//функци€ проверки, €лв€€етс€ ли перва€ буква в слове гласной, а последн€€ - не гласной (согласной)
int func(const char word[]) {
    int len;
    len = 0;

    while (word[len] != '\0') {
        len++;
    }

    if (len == 0) {
        return 0;
    }

    if (is_vowely(word[0]) && !is_vowely(word[len - 1])) {
        return 1;
    }

    return 0;
}
void process_word(const char word[], char good[][MAX_LEN], int *good_count,
                  char bad[][MAX_LEN], int *bad_count) {
    int len;
    char first, last;
    int first_vowel, last_vowel;

    len = strlen(word);
    if (len == 0) {
        return;
    }

    first = tolower((unsigned char)word[0]);
    last = tolower((unsigned char)word[len - 1]);

    first_vowel = (first == 'a' || first == 'e' || first == 'i' || first == 'o' || first == 'u');
    last_vowel  = (last == 'a' || last == 'e' || last == 'i' || last == 'o' || last == 'u');

    if (first_vowel && !last_vowel) {
        if (*good_count < MAX_WORDS) {
            strcpy(good[*good_count], word);
            (*good_count)++;
        }
    } else {
        if (*bad_count < MAX_WORDS) {
            strcpy(bad[*bad_count], word);
            (*bad_count)++;
        }
    }
}

void lab3() {
    char c; //символ с клавиатуры
    char word[100]; //массив дл€ хранени€ слова
    //берем два массива, один заполн€ем словами по условию, другой не по условию. в конце программы выводим все массивы через общую функцию
    int i; //позици€ в слове
    int count; //счетчик слов

    i = 0;
    count = 0;

//ввод текста с клавиатуры, оканчивающегос€ на #
    printf("Enter text. To end enter '#':\n");
//чтение текста по символам
    while ((c = getchar()) != '#') {
//если встретилась буква - добавление в слово, увеличение индекса i
        if (isalpha((unsigned char)c)) {
            if (i < 99) {
                word[i++] = c;
            }
//если встретилась не буква и слово уже набралось, добавление в конец строки \0
        } else {
            if (i > 0) {
                word[i] = '\0';
//проверка слова функцией, увеличение счетчика count
                if (func(word)) {
                    count++;
                }
//подготовка массива дл€ проверки следующего слова
                i = 0;
            }
        }
    }
//проверка последнего слова перед #
    if (i > 0) {
        word[i] = '\0';
        if (func(word)) {
            count++;
        }
    }
//вывод результата
    printf("Amount of words: %d\n", count);

    return 0;
}

void lab3_add()
{
    char c;
    char word[MAX_LEN];
    char good[MAX_WORDS][MAX_LEN];
    char bad[MAX_WORDS][MAX_LEN];
    int i = 0;
    int good_count = 0;
    int bad_count = 0;
    int j;

    printf("Enter text. To end enter '#':\n");

    while ((c = getchar()) != '#') {
        if (isalpha((unsigned char)c)) {
            if (i < MAX_LEN - 1) {
                word[i++] = c;
            }
        } else {
            if (i > 0) {
                word[i] = '\0';
                process_word(word, good, &good_count, bad, &bad_count);
                i = 0;
            }
        }
    }

    if (i > 0) {
        word[i] = '\0';
        process_word(word, good, &good_count, bad, &bad_count);
    }

    printf("\nWords that fit the condition:\n");
    for (j = 0; j < good_count; j++) {
        printf("%s\n", good[j]);
    }

    printf("\nWords that do NOT fit the condition:\n");
    for (j = 0; j < bad_count; j++) {
        printf("%s\n", bad[j]);
    }

    return 0;
}
