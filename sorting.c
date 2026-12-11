#include "sorting.h"

void bubble_sort(deque *d){
    int count = d->size;
    for (int end = count - 1; end > 0; end--){
        int changes = 0;
        int current = pop_front(d);
        for (int i = 0; i < end; i++){
            int next = pop_front(d);
            if (current > next){
                push_back(d, next);
                changes = 1;
            }
            else{
                push_back(d, current);
                current = next;
            }
        }
        push_back(d, current);
        for (int i = end + 1; i < count; i++){
            push_back(d, pop_front(d));
        }
        if (!changes){
            break;
        }
    }
}

static int get(deque *d, int index){
    for (int i = 0; i < index; i++){
        push_back(d, pop_front(d));
    }
    int value = pop_front(d);
    push_front(d, value);
    for (int i = 0; i < index; i++){
        push_front(d, pop_back(d));
    }
    return value;
}

static void set(deque *d, int index, int value){
    for (int i = 0; i < index; i++){
        push_back(d, pop_front(d));
    }
    pop_front(d);
    push_front(d, value);
    for (int i = 0; i < index; i++){
        push_front(d, pop_back(d));
    }
}

static void sift_down(deque *d, int count, int root){
    int value = get(d, root);
    while (root < count / 2){
        int child = 2 * root + 1;
        int next = get(d, child);
        if (child + 1 < count){
            int right = get(d, child + 1);
            if (right > next){
                child++;
                next = right;
            }
        }
        if (value >= next){
            break;
        }
        set(d, root, next);
        root = child;
    }
    set(d, root, value);
}

void heapsort(deque *d){
    int count = d->size;
    for (int i = count / 2 - 1; i >= 0; i--){
        sift_down(d, count, i);
    }
    for (int end = count - 1; end > 0; end--){
        int first = get(d, 0);
        int last = get(d, end);
        set(d, 0, last);
        set(d, end, first);
        sift_down(d, end, 0);
    }
}
