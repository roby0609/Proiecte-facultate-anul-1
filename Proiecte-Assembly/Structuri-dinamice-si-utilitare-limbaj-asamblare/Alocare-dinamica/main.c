#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct vector {
    int *arr;
    int len;
    int cap;
};

extern struct vector *new_vector(int cap);
extern int set_element(struct vector *vec, int elem, int pos);
extern int get_element(struct vector *vec, int pos);
extern int push_element(struct vector *vec, int elem);
extern int pop_element(struct vector *vec);
extern void print_vector(struct vector *vec);
extern void free_vector(struct vector **vec);

int main() {
    int init_cap;

    if (scanf("%d", &init_cap) != 1) {
        return 1;
    }

    struct vector *v = new_vector(init_cap);
    if (v == NULL) {
        return 1;
    }

    char op[10];

    while (scanf("%s", op) != EOF) {
        if (strcmp(op, "set") == 0) {
            int elem, pos;
            if (scanf("%d%d", &elem, &pos) == 2) {
                int ret_pos = set_element(v, elem, pos);
                if (ret_pos != -1) {
                    printf("%d\n", ret_pos);
                }
            }
        } else if (strcmp(op, "get") == 0) {
            int pos;
            if (scanf("%d", &pos) == 1) {
                int elem = get_element(v, pos);
                if (elem != -1) {
                    printf("%d\n", elem);
                }
            }
        } else if (strcmp(op, "push") == 0) {
            int elem;
            if (scanf("%d", &elem) == 1) {
                int pos = push_element(v, elem);
                printf("%d\n", pos);
            }
        } else if (strcmp(op, "pop") == 0) {
            int elem = pop_element(v);
            if (elem != -1) {
                printf("%d\n", elem);
            }
        } else if (strcmp(op, "print") == 0) {
            print_vector(v);
        } else if (strcmp(op, "free") == 0) {
            free_vector(&v);
            break;
        } else {
            printf("Wrong command\n");
            break;
        }
    }

    return 0;
}