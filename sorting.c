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

static void split(deque *d, deque *left, deque *right){
    while (!is_empty(d)){
        push_back(left, pop_front(d));
        if (!is_empty(d)){
            push_back(right, pop_front(d));
        }
    }
}

static void join(deque *d, deque *left, deque *right){
    while (!is_empty(left) || !is_empty(right)){
        if (!is_empty(left)){
            push_back(d, pop_front(left));
        }
        if (!is_empty(right)){
            push_back(d, pop_front(right));
        }
    }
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

static int take_leaf(deque *d){
    int root = pop_front(d);
    if (is_empty(d)){
        return root;
    }
    deque left = {0};
    deque right = {0};
    split(d, &left, &right);
    int value = take_leaf(&left);
    push_back(d, root);
    join(d, &right, &left);
    return value;
}

void heapsort(deque *d){
    deque result = {0};
    build(d);
    while (!is_empty(d)){
        int leaf = take_leaf(d);
        if (is_empty(d)){
            push_front(&result, leaf);
        }
        else{
            int root = pop_front(d);
            push_front(&result, root);
            push_front(d, leaf);
            sift_down(d);
        }
    }
    move(&result, d);
}
