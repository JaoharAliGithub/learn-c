#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>

typedef struct {
    void *data;       // beginning of the elements
    size_t len;       // how many are in use
    size_t cap;       // how many fit
    size_t elem_size; // bytes per element
    void *curr;       // first unused slot
} vector;

vector init(size_t elem_size) {
    void *ptr = malloc(elem_size);
    vector v;
    v.data = ptr;
    v.len = 0;
    v.cap = 1;
    v.elem_size = elem_size;
    v.curr = ptr;
    return v;
}

void emplace(vector *v, const void *new) {
    if (v->cap > v->len) { // no need to realloc
        v->curr = (char *)memcpy(v->curr, new, v->elem_size) + v->elem_size;
        v->len += 1;

    } else { // double the memory
        size_t new_cap = (v->cap == 0) ? 1 : v->cap * 2;
        v->data = realloc(v->data, new_cap * (v->elem_size));
        void *next = (char *)(v->data) + (v->elem_size) * (v->len);
        v->curr = (char *)memcpy(next, new, v->elem_size) + v->elem_size;
        v->len += 1;
        v->cap *= 2;
    }
}

void *read_index(vector *v, size_t index) {
    if (index >= v->len) {
        return NULL;
    } else {
        void *usr = (char *)v->data + (index * v->elem_size);
        return usr;
    }
}

void remove_back(vector *v) {
    if (v->len == 0) {
        return;
    }
    v->curr = (char *)v->curr - (v->elem_size);
    v->len -= 1;
    if (((v->len) <= (v->cap) / 2) && v->cap > 1) {
        v->cap = (v->cap) / 2;
        v->data = realloc(v->data, (v->cap) * (v->elem_size));
        v->curr = (char *)v->data + (v->len) * (v->elem_size);
    }
    return;
}

void remove_index(vector *v, size_t index) {
    if (index >= v->len) {
        return;
    } else {
        void *to_del = (char *)v->data + index * (v->elem_size);
        void *new_block = (char *)v->data + (index + 1) * (v->elem_size);
        size_t remaining_bytes = (v->len - (index + 1)) * v->elem_size;
        new_block = memmove(to_del, new_block,
                            remaining_bytes); // starts where we delete from
        remove_back(v);
        return;
    }
}

void destroy(vector *v) {
    free(v->data);
    v->len = 0;
    v->cap = 0;
    v->data = NULL;
    v->curr = NULL;
}