#include "files.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

int is_txt(char *name){
    char *dot = strrchr(name, '.');
    return dot != NULL && strcmp(dot, ".txt") == 0;
}

int read_numbers(FILE *file, deque *d, int line){
    int size = 100;
    char *input = malloc(size);
    char *text = NULL;
    char *endptr;
    long int value;
    size_t length = 0;

    if (input == NULL){
        fprintf(stderr, "не хватает памяти\n");
        return 0;
    }
    while (fgets(input, size, file) != NULL){
        size_t part = strlen(input);
        char *temp = realloc(text, length + part + 1);
        if (temp == NULL){
            fprintf(stderr, "не хватает памяти\n");
            free(input);
            free(text);
            return 0;
        }
        text = temp;
        memcpy(text + length, input, part + 1);
        length += part;
        if (line && strchr(input, '\n') != NULL){
            break;
        }
    }
    free(input);
    if (ferror(file)){
        fprintf(stderr, "ошибка чтения\n");
        free(text);
        return 0;
    }

    char *current = text;
    int result = 1;
    // while (current != NULL && *current != '\0'){
    while (current && *current){
        while (isspace((unsigned char)*current)){
            current++;
        }
        if (*current == '\0'){
            break;
        }
        errno = 0;
        value = strtol(current, &endptr, 10);
        if (errno == ERANGE || value < INT_MIN || value > INT_MAX){
            fprintf(stderr, "число вне диапазона int\n");
            result = 0;
            break;
        }
        if (endptr == current || (*endptr != '\0' && !isspace((unsigned char)*endptr))){
            fprintf(stderr, "нужно вводить целые числа через пробел\n");
            result = 0;
            break;
        }
        push_back(d, (int)value);
        current = endptr;
    }
    free(text);
    return result;
}

void print_numbers(FILE *file, deque *d){
    deque temp = {0};
    int first = 1;
    while (!is_empty(d)){
        int value = pop_front(d);
        push_back(&temp, value);
        fprintf(file, first ? "%d" : " %d", value);
        first = 0;
    }
    while (!is_empty(&temp)){
        push_back(d, pop_front(&temp));
    }
    fputc('\n', file);
}

void copy(deque *from, deque *to){
    deque temp = {0};
    while (!is_empty(from)){
        int value = pop_front(from);
        push_back(&temp, value);
        push_back(to, value);
    }
    while (!is_empty(&temp)){
        push_back(from, pop_front(&temp));
    }
}

int show_file(char *name){
    if (!is_txt(name)){
        fprintf(stderr, "для просмотра разрешены только файлы .txt\n");
        return 0;
    }
    FILE *file = fopen(name, "r");
    if (file == NULL){
        perror(name);
        return 0;
    }
    int size = 1024;
    char *input = malloc(size);
    if (input == NULL){
        fprintf(stderr, "не хватает памяти\n");
        fclose(file);
        return 0;
    }
    while (fgets(input, size, file) != NULL){
        fputs(input, stdout);
    }
    free(input);
    int result = !ferror(file) && !ferror(stdout);
    if (fclose(file) != 0){
        result = 0;
    }
    return result;
}
