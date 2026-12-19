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

void level(deque *source, deque *parents, deque *result){
    if (is_empty(parents)){
        return;
    }
    int parent = pop_back(parents);
    level(source, parents, result);
    push_back(result, parent);
    if (!is_empty(source)){
        push_back(parents, pop_front(source));
    }
    if (!is_empty(source)){
        push_back(parents, pop_front(source));
    }
}

void split(deque *dq, deque *left, deque *right, deque *a, deque *b){
    if (!is_empty(dq)){
        push_back(a, pop_front(dq));
    }
    if (!is_empty(dq)){
        push_back(b, pop_front(dq));
    }
    while (!is_empty(a) || !is_empty(b)){
        level(dq, a, left);
        level(dq, b, right);
    }
}

void join(deque *dq, deque *left, deque *right, deque *a, deque *b){
    if (!is_empty(left)){
        push_back(a, pop_front(left));
    }
    if (!is_empty(right)){
        push_back(b, pop_front(right));
    }
    while (!is_empty(a) || !is_empty(b)){
        level(left, a, dq);
        level(right, b, dq);
    }
}

void process(deque *dq, deque *child, deque *saved, deque *a, deque *b, int full);

void sift_down(deque *dq, deque *left, deque *right, deque *a, deque *b){
    if (is_empty(dq)){
        return;
    }
    int root = pop_front(dq);
    split(dq, left, right, a, b);
    if (!is_empty(left)){
        deque *child = left;
        deque *saved = right;
        int value = pop_front(left);
        push_front(left, value);
        if (!is_empty(right)){
            int other = pop_front(right);
            push_front(right, other);
            if (other > value){
                child = right;
                saved = left;
                value = other;
            }
        }
        if (value > root){
            pop_front(child);
            push_front(child, root);
            root = value;
            process(dq, child, saved, a, b, 0);
        }
    }
    push_back(dq, root);
    join(dq, left, right, a, b);
}

void build(deque *dq, deque *left, deque *right, deque *a, deque *b){
    if (is_empty(dq)){
        return;
    }
    int root = pop_front(dq);
    split(dq, left, right, a, b);
    process(dq, left, right, a, b, 1);
    process(dq, right, left, a, b, 1);
    push_back(dq, root);
    join(dq, left, right, a, b);
    sift_down(dq, left, right, a, b);
}

void process(deque *dq, deque *child, deque *saved, deque *a, deque *b, int full){
    if (is_empty(child)){
        return;
    }
    if (!is_empty(saved)){
        int value = pop_front(saved);
        process(dq, child, saved, a, b, full);
        push_front(saved, value);
    }
    else{
        move(child, dq);
        if (full){
            build(dq, child, saved, a, b);
        }
        else{
            sift_down(dq, child, saved, a, b);
        }
        move(dq, child);
    }
}

void sort_heap(deque *dq, deque *left, deque *right, deque *a, deque *b){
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
    sift_down(dq, left, right, a, b);
    sort_heap(dq, left, right, a, b);
    push_back(dq, root);
}

void heapsort(deque *dq){
    deque left = {0};
    deque right = {0};
    deque a = {0};
    deque b = {0};
    build(dq, &left, &right, &a, &b);
    sort_heap(dq, &left, &right, &a, &b);
}
