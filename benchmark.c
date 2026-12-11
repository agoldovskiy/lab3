#include "benchmark.h"
#include "files.h"
#include "sorting.h"
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <direct.h>

#define TEST_COUNT 8
#define REPEATS 100

static const int sizes[TEST_COUNT] = {100, 250, 500, 750, 1000, 1500, 2000, 3000};

int generate(void){
    _mkdir("data");
    srand(1);
    for (int i = 0; i < TEST_COUNT; i++){
        char name[64];
        snprintf(name, sizeof(name), "data/%d.txt", sizes[i]);
        FILE *file = fopen(name, "w");
        if (file == NULL){
            perror(name);
            return 0;
        }
        for (int j = 0; j < sizes[i]; j++){
            int value = rand() % 20001 - 10000;
            fprintf(file, j == 0 ? "%d" : " %d", value);
        }
        fprintf(file, "\n");
        if (fclose(file) != 0){
            perror(name);
            return 0;
        }
    }
    printf("тестовые файлы записаны в data\n");
    return 1;
}

int benchmark(char *name){
    setlocale(LC_NUMERIC, "Russian");
    FILE *result = fopen(name, "w");
    if (result == NULL){
        perror(name);
        return 0;
    }
    fprintf(result, "size;bubble;heap\n");
    for (int i = 0; i < TEST_COUNT; i++){
        char input[64];
        snprintf(input, sizeof(input), "data/%d.txt", sizes[i]);
        FILE *file = fopen(input, "r");
        if (file == NULL){
            perror(input);
            fclose(result);
            return 0;
        }
        deque original = {0};
        int ok = read_numbers(file, &original, 0);
        fclose(file);
        if (!ok || original.size != sizes[i]){
            fprintf(stderr, "некорректные данные в %s\n", input);
            clear(&original);
            fclose(result);
            return 0;
        }
        deque a[REPEATS] = {0};
        deque b[REPEATS] = {0};
        for (int j = 0; j < REPEATS; j++){
            copy(&original, &a[j]);
            copy(&original, &b[j]);
        }
        clock_t start = clock();
        for (int j = 0; j < REPEATS; j++){
            bubble_sort(&a[j]);
        }
        double first = (double)(clock() - start) / CLOCKS_PER_SEC / REPEATS;
        start = clock();
        for (int j = 0; j < REPEATS; j++){
            heapsort(&b[j]);
        }
        double second = (double)(clock() - start) / CLOCKS_PER_SEC / REPEATS;
        for (int j = 0; j < REPEATS; j++){
            clear(&a[j]);
            clear(&b[j]);
        }
        clear(&original);
        fprintf(result, "%d;%.9f;%.9f\n", sizes[i], first, second);
        printf("%d: %.9f с, %.9f с\n", sizes[i], first, second);
        fflush(stdout);
    }
    if (fclose(result) != 0){
        perror(name);
        return 0;
    }
    printf("результаты записаны в %s\n", name);
    return 1;
}
