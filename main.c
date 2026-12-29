#include <stdio.h>
#include <string.h>
#include "files.h"
#include "sorting.h"
#include "benchmark.h"
#include <windows.h>

int sort_numbers(FILE *input, char *name, int line){
    deque original = {0};
    deque dq_sorted1 = {0};
    deque dq_sorted2 = {0};
    int ok = read_numbers(input, &original, line);
    if (input != stdin && fclose(input) != 0){
        ok = 0;
    }
    if (!ok || is_empty(&original)){
        fprintf(stderr, "нужен непустой ряд целых чисел\n");
        clear(&original);
        return 0;
    }
    if (!is_txt(name)){
        fprintf(stderr, "выходной файл должен иметь расширение .txt\n");
        clear(&original);
        return 0;
    }
    FILE *file = fopen(name, "w");
    if (file == NULL){
        perror(name);
        clear(&original);
        return 0;
    }

    printf("исходный ряд:\n");
    print_numbers(stdout, &original);
    fprintf(file, "исходный ряд:\n");
    print_numbers(file, &original);
    copy(&original, &dq_sorted1);
    copy(&original, &dq_sorted2);
    bubble_sort(&dq_sorted1);
    heapsort(&dq_sorted2);

    printf("пузырек:\n");
    print_numbers(stdout, &dq_sorted1);
    fprintf(file, "пузырек:\n");
    print_numbers(file, &dq_sorted1);
    printf("пирамидальная:\n");
    print_numbers(stdout, &dq_sorted2);
    fprintf(file, "пирамидальная:\n");
    print_numbers(file, &dq_sorted2);
    ok = !ferror(file);
    if (fclose(file) != 0){
        ok = 0;
    }
    clear(&original);
    clear(&dq_sorted1);
    clear(&dq_sorted2);
    if (!ok){
        fprintf(stderr, "ошибка записи %s\n", name);
        return 0;
    }
    printf("ряды записаны в %s\n", name);
    return 1;
}

void help(){
    printf("lab4 [--out файл]\n");
    printf("lab4 --input файл [--out файл]\n");
    printf("lab4 --file файл\n");
    printf("lab4 --test [файл.csv]\n");
}

int main(int argc, char *argv[]){
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    if (argc == 2 && strcmp(argv[1], "--help") == 0){
        help();
        return 0;
    }
    if (argc == 3 && strcmp(argv[1], "--file") == 0){
        return !show_file(argv[2]);
    }
    if ((argc == 2 || argc == 3) && strcmp(argv[1], "--test") == 0){
        printf("результаты будут записаны в times.csv\n");
        return !benchmark(argc == 3 ? argv[2] : "times.csv");
    }

    char *input_name = NULL;
    char *output_name = "result.txt";
    int output_given = 0;
    for (int i = 1; i < argc; i++){
        if (strcmp(argv[i], "--input") == 0 && i + 1 < argc && input_name == NULL){

            input_name = argv[++i];
        }
        else if (strcmp(argv[i], "--out") == 0 && i + 1 < argc && !output_given){
            output_name = argv[++i];
            output_given = 1;
        }
        else{
            help();
            return 1;
        }
    }
    FILE *input = stdin;
    if (input_name != NULL){
        if (!is_txt(input_name)){
            fprintf(stderr, "входной файл должен иметь расширение .txt\n");
            return 1;
        }
        input = fopen(input_name, "r");
        if (input == NULL){
            perror(input_name);
            return 1;
        }
    }
    else{
        printf("введите целые числа через пробел:\n");
    }
    sort_numbers(input, output_name, input_name == NULL);
    return 0;
}
