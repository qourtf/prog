#include <stdio.h>
#include <ctype.h>
#include "../include/lab4.h"
#include "../include/add.h"

#define YES 1
#define NO 0
#define MAXLINE 1000

int is_vowel(char c);
void process_line(char buffer[]);

int is_vowel(char c)
{
    c = tolower(c); //приведение к нижнему регистру

    return (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' || c == 'y');
}
void process_line(char buffer[])
{
    char c;       // текущий символ
    char prev_c;  // предыдущий символ
    int flag;     // признак слова
    int found;    // найден ли признак (две гласные, идущие подряд)
    int i;        // позиция слова
    int pos;      // позиция символа в слове
    int start;    // начало слова
    int j;

    flag = NO;
    found = NO;
    prev_c = ' ';
    start = 0;
    i = 0;
    pos = 0;

    do
    {
        c = buffer[i];

        if (c == ' ' || c == '.' || c == ',' || c == '\n' || c == '\0')
        {
            if (flag == YES)
            {
                if (found == NO)
                {
                    for (j = start; j < i; j++)
                        buffer[pos++] = buffer[j];
                }
            }

            flag = NO;
            found = NO;

            //избавление от лишних пробелов в выводе
            if (c == ' ')
            {
                if (pos > 0 && buffer[pos - 1] != ' ')
                    buffer[pos++] = c;
            }
            else
            {
                buffer[pos++] = c;
            }
        }
        else
        {
            if (flag == NO)
                start = i;

            if (is_vowel(prev_c) && is_vowel(c))
                found = YES;

            flag = YES;
        }

        prev_c = c;
        i++;

    } while (c != '\0');
}

// проверка: является ли символ гласной буквой
int is_vowel(char c);

// обработка строки: "хорошие" слова остаются в буфере, "плохие" (с двумя гласными подряд) записываются в файл bad_words
void process_lines(char buffer[], FILE *out);

// Функция проверки гласной
int is_vowels(char c)
{
    c = tolower(c); // приводим символ к нижнему регистру

    return (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' || c == 'y');
}
void process_lines(char buffer[], FILE *out)
{
    char c;          // текущий символ
    char prev_c;     // предыдущий символ
    int flag = NO;   // находимся ли внутри слова
    int found = NO;  // найдено ли подряд 2 гласные
    int i = 0;       // текущая позиция в исходной строке
    int pos = 0;     // позиция записи в результирующей строке
    int start = 0;   // индекс начала текущего слова
    int j;

    prev_c = ' ';    // начально считаем, что предыдущий символ — пробел

    // обрабатываем строку посимвольно
    do
    {
        c = buffer[i];

        // проверка: встретили разделитель (конец слова)
        if (c == ' ' || c == '.' || c == ',' || c == '\n' || c == '\0')
        {
            // если до этого мы были внутри слова
            if (flag == YES)
            {
                if (found == NO)
                {
                    // "хорошее" слово → копируем его в результат
                    for (j = start; j < i; j++)
                        buffer[pos++] = buffer[j];
                }
                else
                {
                    // "плохое" слово → записываем в файл
                    for (j = start; j < i; j++)
                        fputc(buffer[j], out);

                    fputc('\n', out); // каждое слово с новой строки
                }
            }
            // сбрасываем состояние для нового слова
            flag = NO;
            found = NO;

            // обработка пробелов: не допускаем несколько пробелов подряд в результате
            if (c == ' ')
            {
                if (pos > 0 && buffer[pos - 1] != ' ')
                    buffer[pos++] = c;
            }
            else
            {
                // остальные разделители копируем как есть
                buffer[pos++] = c;
            }
        }
        else
        {
            // если только что началось слово — запоминаем его начало
            if (flag == NO)
                start = i;

            // проверяем, есть ли две гласные подряд
            if (is_vowels(prev_c) && is_vowels(c))
                found = YES;

            flag = YES; // внутри слова
        }

        prev_c = c; // обновляем предыдущий символ
        i++;        // переходим к следующему символу

    } while (c != '\0'); // пока не дошли до конца строки
}

void lab4()
{
    char line[MAXLINE];

    fgets(line, MAXLINE, stdin);
    process_line(line);
    puts(line);

    return 0;
}

void lab4_add()
{
    char line[MAXLINE];

    // открываем файл для записи "плохих" слов
    FILE *out = fopen("bad_words.txt", "w"); //"bad_words.txt" — имя файла, "w" — режим записи (файл создаётся или перезаписывается)

    if (out == NULL)
    {
        printf("Error\n");
        return 1;
    }
    fgets(line, MAXLINE, stdin);  // читаем строку с клавиатуры
    process_lines(line, out);      // обрабатываем строку
    fclose(out);                  // закрываем файл
    puts(line);                   // выводим "очищенную" строку

    return 0;
}
