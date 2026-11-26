#include "sorting.h"
#include <stdio.h>
#include <stdlib.h>

void bubble_sort(deque *d){
    int changes = 1;
    node *current = d->first;
    while (changes){
        current = d->first;
        changes = 0;
        while (current != NULL && current->next != NULL){
            if (current->value > current->next->value){
                changes = 1;
                int temp = current->next->value;
                current->next->value = current->value;
                current->value = temp;
            } 
            current = current->next;
        }
    }
    current = d->first;
    
    while (current != NULL && current->next != NULL){
        printf("%d ", current->value);
        current = current->next;
    }
    printf("%d", current->value);
}

static void sift_down(int *values, size_t count, size_t root){
    while (root < count / 2){
        size_t child = 2 * root + 1;
        if (child + 1 < count && values[child + 1] > values[child]){
            child++;
        }
        if (values[root] >= values[child]){
            break;
        }
        int temp = values[root];
        values[root] = values[child];
        values[child] = temp;
        root = child;
    }
}

void heapsort(deque *d){
    if (d == NULL || d->first == NULL || d->first->next == NULL){
        return;
    }
    size_t count = 0;
    for (node *current = d->first; current != NULL; current = current->next){
        count++;
    }
    int *values = malloc(count * sizeof(int));
    size_t i = 0;
    for (node *current = d->first; current != NULL; current = current->next){
        values[i++] = current->value;
    }

    for (i = count / 2; i > 0; i--){
        sift_down(values, count, i - 1);
    }
    for (i = count - 1; i > 0; i--){
        int temp = values[0];
        values[0] = values[i];
        values[i] = temp;
        sift_down(values, i, 0);
    }

    i = 0;
    for (node *current = d->first; current != NULL; current = current->next){
        printf("%d ", values[i]);
        current->value = values[i++];
    }
    free(values);
}

