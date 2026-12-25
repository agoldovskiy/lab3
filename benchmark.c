#include "benchmark.h"
#include "files.h"
#include "sorting.h"
#include <time.h>
#include <locale.h>
#include <stdlib.h>
#include <string.h>

#define REPEATS 10

char *names[] = {"10", "20", "50", "100", "250", "500", "750", "1000", "1500", "2000", "3000", NULL};

int benchmark(char *name){
    setlocale(LC_NUMERIC, "Russian");
    FILE *result = fopen(name, "w");
    if (result == NULL){
        perror(name);
        return 0;
    }
    fprintf(result, "data;bubble;heap\n");
    for (char **label = names; *label != NULL; label++){
        size_t length = strlen(*label) + 10;
        char *input = malloc(length);
        if (input == NULL){
            fprintf(stderr, "не хватает памяти\n");
            fclose(result);
            return 0;
        }
        snprintf(input, length, "data/%s.txt", *label);
        FILE *file = fopen(input, "r");
        if (file == NULL){
            perror(input);
            free(input);
            fclose(result);
            return 0;
        }
        deque original = {0};
        int ok = read_numbers(file, &original, 0);
        fclose(file);
        if (!ok || is_empty(&original)){
            fprintf(stderr, "некорректные данные в %s\n", input);
            free(input);
            clear(&original);
            fclose(result);
            return 0;
        }
        free(input);
        double first = 0;
        double second = 0;
        for (int run = 0; run < REPEATS; run++){
            deque a = {0};
            deque b = {0};
            copy(&original, &a);
            copy(&original, &b);
            clock_t start = clock();
            bubble_sort(&a);
            first += (double)(clock() - start) / CLOCKS_PER_SEC;
            start = clock();
            heapsort(&b);
            second += (double)(clock() - start) / CLOCKS_PER_SEC;
            clear(&a);
            clear(&b);
        }
        clear(&original);
        first /= REPEATS;
        second /= REPEATS;
        fprintf(result, "%s;%.9f;%.9f\n", *label, first*1000, second*1000);
        // printf("%s: %.9f с, %.9f с\n", *label, first, second);
        fflush(stdout);
    }
    if (fclose(result) != 0){
        perror(name);
        return 0;
    }
    // printf("результаты записаны в %s\n", name);
    return 1;
}
