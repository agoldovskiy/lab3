#include "files.h"
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

int read_numbers(FILE *file, deque *d, int line){
    int ch;
    while ((ch = fgetc(file)) != EOF){
        if (line && ch == '\n'){
            break;
        }
        if (isspace((unsigned char)ch)){
            continue;
        }
        char input[64];
        int length = 0;
        do{
            if (length == (int)sizeof(input) - 1){
                fprintf(stderr, "слишком длинное число\n");
                return 0;
            }
            input[length++] = (char)ch;
            ch = fgetc(file);
        } while (ch != EOF && !isspace((unsigned char)ch));
        input[length] = '\0';

        char *endptr;
        errno = 0;
        long value = strtol(input, &endptr, 10);
        if (errno == ERANGE || value < INT_MIN || value > INT_MAX){
            fprintf(stderr, "число вне диапазона int\n");
            return 0;
        }
        if (endptr == input || endptr != input + length){
            fprintf(stderr, "нужно вводить целые числа через пробел\n");
            return 0;
        }
        push_back(d, (int)value);
        if (line && ch == '\n'){
            break;
        }
    }
    if (ferror(file)){
        fprintf(stderr, "ошибка чтения\n");
        return 0;
    }
    return 1;
}

void print_numbers(FILE *file, deque *d){
    int count = d->size;
    for (int i = 0; i < count; i++){
        int value = pop_front(d);
        push_back(d, value);
        fprintf(file, i == 0 ? "%d" : " %d", value);
    }
    fputc('\n', file);
}

void copy(deque *from, deque *to){
    int count = from->size;
    for (int i = 0; i < count; i++){
        int value = pop_front(from);
        push_back(from, value);
        push_back(to, value);
    }
}

int show_file(char *name){
    FILE *file = fopen(name, "r");
    if (file == NULL){
        perror(name);
        return 0;
    }
    char input[1024];
    while (fgets(input, sizeof(input), file) != NULL){
        fputs(input, stdout);
    }
    int result = !ferror(file) && !ferror(stdout);
    if (fclose(file) != 0){
        result = 0;
    }
    return result;
}
