#include "deque.h"
#include <stdio.h>

int is_empty(deque *d){
    if (d->first == NULL && d->last == NULL){
        return 1;
    }
    return 0;
}