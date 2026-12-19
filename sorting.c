#include "sorting.h"

void move(deque *from, deque *to){
    while (!is_empty(from)){
        push_back(to, pop_front(from));
    }
}

void bubble_sort(deque *dq){
    int changes = 1;
    deque temp = {0};
    while (changes && !is_empty(dq)){
        changes = 0;
        int current = pop_front(dq);
        while (!is_empty(dq)){
            int next = pop_front(dq);
            if (current > next){
                push_back(&temp, next);
                changes = 1;
            }
            else{
                push_back(&temp, current);
                current = next;
            }
        }
        push_back(&temp, current);
        move(&temp, dq);
    }
}

int level(deque *source, deque *work, deque *result){
    if (is_empty(work)){
        return 0;
    }
    int parent = pop_back(work);
    int changes = level(source, work, result);
    if (!is_empty(source)){
        int left = pop_front(source);
        if (!is_empty(source)){
            int right = pop_front(source);
            if (right > left){
                if (right > parent){
                    int temp = parent;
                    parent = right;
                    right = temp;
                    changes = 1;
                }
            }
            else if (left > parent){
                int temp = parent;
                parent = left;
                left = temp;
                changes = 1;
            }
            push_back(work, left);
            push_back(work, right);
        }
        else{
            if (left > parent){
                int temp = parent;
                parent = left;
                left = temp;
                changes = 1;
            }
            push_back(work, left);
        }
    }
    push_back(result, parent);
    return changes;
}

int sift_down(deque *dq, deque *work, deque *result){
    if (is_empty(dq)){
        return 0;
    }
    int changes = 0;
    push_back(work, pop_front(dq));
    while (!is_empty(work)){
        if (level(dq, work, result)){
            changes = 1;
        }
    }
    move(result, dq);
    return changes;
}

void sort_heap(deque *dq, deque *work, deque *result){
    if (is_empty(dq)){
        return;
    }
    int last = pop_back(dq);
    if (is_empty(dq)){
        push_back(dq, last);
        return;
    }
    int root = pop_front(dq);
    push_front(dq, last);
    sift_down(dq, work, result);
    sort_heap(dq, work, result);
    push_back(dq, root);
}

void heapsort(deque *dq){
    deque work = {0};
    deque result = {0};
    int changes = 1;
    while (changes){
        changes = sift_down(dq, &work, &result);
    }
    sort_heap(dq, &work, &result);
}
