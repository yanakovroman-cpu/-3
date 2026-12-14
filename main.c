#include "stack.h"
#include "input.h"
#include "tests.h"
#include <stdio.h>
#include <locale.h>
#include <string.h>
#include <stdlib.h>


int main(int argc, char *argv[]) {
    char inp[10], len_s[10], header[32];
    char *end, *name, *filename;
    int file_mode, repeat = 1, status, length, read_ok, i;
    long int mode, len, answer, saved_length;
    double time_insertion;
    ELEM *stack;
    FILE *file;

    setlocale(LC_ALL, "ru_RU.UTF-8");
    file_mode = argc == 3 && strcmp(argv[1], "--file") == 0;
    if (argc == 1 || file_mode) {
        while (repeat) {
            status = STATUS_OK;
            mode = 0;
            len = 0;
            answer = 0;
            time_insertion = 0;
            stack = NULL;
            length = 0;

            if (file_mode) { name = argv[2]; }
            else {
                printf("\nВыберите режим:\n");
                printf("1 - Ручной ввод\n");
                printf("2 - Автоматическое заполнение\n");
                printf("0 - Выход\n");
                while (1) {
                    fgets(inp, sizeof(inp), stdin);
                    mode = strtol(inp, &end, 10);
                    if ((mode != 1 && mode != 2 && mode != 0) || (*end != '\0' && *end != '\n')) {
                        printf("Ошибка. Введите корректный режим.");
                        continue;
                    }
                    break;
                }
                if (mode == 0) {
                    break;
                }
                name = mode == 1 ? "last_stack.txt" : "last_gen_stack.txt";
            }

            do {
                if (mode == 1) {
                    while (1) {
                        printf("Введите последовательность: ");
                        status = input_stack(&stack, &length);
                        if (status == STATUS_INVALID_INPUT) {
                            if (length > MAX_ROW_LENGTH) { printf("Ошибка. Ряд длиннее %d символов.\n", MAX_ROW_LENGTH); }
                            else { printf("Ошибка. Введите корректные целые числа.\n"); }
                            continue;
                        }
                        if (status == STATUS_MEMORY_ERROR) {
                            printf("Ошибка. Недостаток памяти.\n");
                            break;
                        }
                        break;
                    }
                    if (status != STATUS_OK) {
                        break;
                    }
                }
                else if (mode == 2) {
                    printf("Введите количество чисел для генерации: ");
                    while (1) {
                        fgets(len_s, sizeof(len_s), stdin);
                        len = strtol(len_s, &end, 10);
                        if (*end != '\0' && *end != '\n') {
                            printf("Ошибка. Введите корректное число.");
                            continue;
                        }
                        break;
                    }
                    if (len < 1 || len > MAX_ROW_LENGTH) {
                        printf("Ошибка. Недопустимое количество чисел.\n");
                        break;
                    }
                    status = generation_stack(&stack, len, &length);
                    if (status == STATUS_MEMORY_ERROR) {
                        printf("Ошибка. Недостаток памяти.\n");
                        break;
                    }
                    else if (status == STATUS_INVALID_INPUT) {
                        printf("Ошибка. Ряд длиннее %d символов.\n", MAX_ROW_LENGTH);
                        break;
                    }
                    else if (status == STATUS_STACK_NOT_EMPTY) {
                        printf("Ошибка. Стек уже заполнен.\n");
                        break;
                    }
                }

                if (!file_mode) {
                    status = write_stack(&stack, name, "w", length);
                    if (status == STATUS_OK) {
                        status = time_insertion_sort(&stack, &time_insertion);
                    }
                    if (status == STATUS_OK) {
                        status = write_stack(&stack, name, "a", length);
                    }
                    if (status != STATUS_OK) {
                        if (status == STATUS_MEMORY_ERROR) {
                            printf("Ошибка. Недостаток памяти.\n");
                        }
                        else if (status == STATUS_TIMER_ERROR) {
                            printf("Ошибка. Не удалось измерить время сортировки.\n");
                        }
                        else {
                            printf("Ошибка записи в файл %s.\n", name);
                        }
                        break;
                    }
                }

                file = fopen(name, "r");
                if (file == NULL) {
                    printf("Ошибка. Не удалось открыть файл %s.\n", name);
                    break;
                }

                if (fgets(header, sizeof(header), file) == NULL) {
                    fclose(file);
                    printf("Ошибка. Не удалось прочитать длину ряда.\n");
                    break;
                }
                saved_length = strtol(header, &end, 10);
                if (saved_length < 1 || saved_length > MAX_ROW_LENGTH ||
                    (strcmp(end, "\n") != 0 && strcmp(end, "\r\n") != 0)) {
                    fclose(file);
                    printf("Ошибка. Некорректная длина ряда в файле.\n");
                    break;
                }

                length = (int)saved_length;
                char original[length + 3], sorted[length + 3];
                read_ok = fgets(original, sizeof(original), file) != NULL && fgets(sorted, sizeof(sorted), file) != NULL;
                if (fclose(file) == EOF || !read_ok) {
                    printf("Ошибка. Не удалось прочитать оба ряда.\n");
                    break;
                }

                original[strcspn(original, "\r\n")] = '\0';
                sorted[strcspn(sorted, "\r\n")] = '\0';
                if (strlen(original) != (size_t)length || strlen(sorted) != (size_t)length) {
                    printf("Ошибка. Длина рядов не совпадает с указанной в файле.\n");
                    break;
                }

                if (file_mode) {
                    filename = name;
                    for (i = 0; name[i] != '\0'; i++) {
                        if (name[i] == '\\' || name[i] == '/') {
                            filename = name + i + 1;
                        }
                    }

                    if (strcmp(filename, "last_gen_stack.txt") == 0) {
                        printf("Предыдущий сгенерированный ряд: %s\n", original);
                    }
                    else {
                        printf("Предыдущий введенный ряд: %s\n", original);
                    }
                    printf("Предыдущий отсортированный ряд: %s\n", sorted);
                }
                else {
                    if (mode == 1) {
                        printf("Отсортированная последовательность: %s\n", sorted);
                    }
                    else {
                        printf("Сгенерированный ряд: %s\n", original);
                        printf("Отсортированный ряд: %s\n", sorted);
                    }
                    printf("Время выполнения: %.9f сек.\n", time_insertion);
                }
            }
            while (0);

            clean(stack);
            if (file_mode) {
                break;
            }

            while (1) {
                printf("\nНачать заново? (1 - да, 0 - нет): ");
                if (fgets(inp, sizeof(inp), stdin) == NULL) {
                    repeat = 0;
                    break;
                }

                answer = strtol(inp, &end, 10);
                if ((answer != 0 && answer != 1) || end == inp || (*end != '\0' && *end != '\n')) {
                    printf("Ошибка. Введите 1 или 0.\n");
                    continue;
                }

                repeat = answer;
                break;
            }
        }
        return 0;
    }
    else if (argc == 2 && strcmp(argv[1], "--test") == 0) {
        status = run_tests();
        switch (status) {
            case STATUS_OK:
                printf("Результаты записаны в time_of_process.txt\n");
                break;
            case STATUS_MEMORY_ERROR:
                printf("Ошибка. Недостаточно памяти для теста.\n");
                break;
            case STATUS_FILE_ERROR:
                printf("Ошибка. Не удалось сохранить результаты в time_of_process.txt\n");
                break;
            case STATUS_TIMER_ERROR:
                printf("Ошибка. Не удалось измерить время сортировки.\n");
                break;
            default:
                printf("Ошибка тестирования. Код %d\n", status);
        }
        return 0;
    }
    else {
        printf("Ошибка аргументов командной строки");
    }
}
