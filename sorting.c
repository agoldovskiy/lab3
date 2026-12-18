#include "sorting.h"

static void move(deque *from, deque *to){
    while (!is_empty(from)){
        push_back(to, pop_front(from));
    }
}

void bubble_sort(deque *d){
    int changes = 1;
    deque temp = {0};
    while (changes && !is_empty(d)){
        changes = 0;
        int current = pop_front(d);
        while (!is_empty(d)){
            int next = pop_front(d);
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
        move(&temp, d);
    }
}

static void level(deque *source, deque *parents, deque *result, deque *children){
    while (!is_empty(parents)){
        push_back(result, pop_front(parents));
        if (!is_empty(source)){
            push_back(children, pop_front(source));
        }
        if (!is_empty(source)){
            push_back(children, pop_front(source));
        }
    }
}

static void split_level(deque *d, deque *left, deque *right, deque *a, deque *b){
    if (is_empty(a) && is_empty(b)){
        return;
    }
    deque next_left = {0};
    deque next_right = {0};
    level(d, a, left, &next_left);
    level(d, b, right, &next_right);
    split_level(d, left, right, &next_left, &next_right);
}

static void split(deque *d, deque *left, deque *right){
    deque a = {0};
    deque b = {0};
    if (!is_empty(d)){
        push_back(&a, pop_front(d));
    }
    if (!is_empty(d)){
        push_back(&b, pop_front(d));
    }
    split_level(d, left, right, &a, &b);
}

static void join_level(deque *d, deque *left, deque *right, deque *a, deque *b){
    if (is_empty(a) && is_empty(b)){
        return;
    }
    deque next_left = {0};
    deque next_right = {0};
    level(left, a, d, &next_left);
    level(right, b, d, &next_right);
    join_level(d, left, right, &next_left, &next_right);
}

static void join(deque *d, deque *left, deque *right){
    deque a = {0};
    deque b = {0};
    if (!is_empty(left)){
        push_back(&a, pop_front(left));
    }
    if (!is_empty(right)){
        push_back(&b, pop_front(right));
    }
    join_level(d, left, right, &a, &b);
}

static void sift_down(deque *d){
    if (is_empty(d)){
        return;
    }
    int root = pop_front(d);
    deque left = {0};
    deque right = {0};
    split(d, &left, &right);
    if (!is_empty(&left)){
        deque *child = &left;
        int value = pop_front(&left);
        push_front(&left, value);
        if (!is_empty(&right)){
            int other = pop_front(&right);
            push_front(&right, other);
            if (other > value){
                child = &right;
                value = other;
            }
        }
        if (value > root){
            pop_front(child);
            push_front(child, root);
            root = value;
            sift_down(child);
        }
    }
    push_back(d, root);
    join(d, &left, &right);
}

static void build(deque *d){
    if (is_empty(d)){
        return;
    }
    int root = pop_front(d);
    deque left = {0};
    deque right = {0};
    split(d, &left, &right);
    build(&left);
    build(&right);
    push_back(d, root);
    join(d, &left, &right);
    sift_down(d);
}

void heapsort(deque *d){
    deque result = {0};
    build(d);
    while (!is_empty(d)){
        int last = pop_back(d);
        if (is_empty(d)){
            push_front(&result, last);
        }
        else{
            int root = pop_front(d);
            push_front(&result, root);
            push_front(d, last);
            sift_down(d);
        }
    }
    move(&result, d);
}
