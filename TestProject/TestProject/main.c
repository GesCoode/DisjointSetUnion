#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int child;
    int root;
} Operation;

int* parent;
int* size_arr;
Operation* stack;
int stack_top = 0;
int stack_capacity = 10000;

int find_set(int x) {
    while (parent[x] != x) {
        x = parent[x];
    }
    return x;
}

void unite(int a, int b) {
    int root_a = find_set(a);
    int root_b = find_set(b);
    Operation op;

    if (stack_top >= stack_capacity) {
        stack_capacity *= 2;
        stack = (Operation*)realloc(stack, stack_capacity * sizeof(Operation));
        if (!stack) exit(0);
    }

    if (root_a == root_b) {
        op.child = -1;
        op.root = -1;
        stack[stack_top++] = op;
        return;
    }

    if (size_arr[root_a] < size_arr[root_b]) {
        int tmp = root_a;
        root_a = root_b;
        root_b = tmp;
    }

    op.child = root_b;
    op.root = root_a;
    stack[stack_top++] = op;

    parent[root_b] = root_a;
    size_arr[root_a] += size_arr[root_b];
}

void undo() {
    Operation op;
    if (stack_top == 0) return;
    op = stack[--stack_top];
    if (op.child != -1) {
        size_arr[op.root] -= size_arr[op.child];
        parent[op.child] = op.child;
    }
}

void handle_U() {
    int a, b;
    if (scanf("%d %d", &a, &b) == 2) unite(a, b);
}

void handle_E() {
    int a, b;
    if (scanf("%d %d", &a, &b) == 2) {
        if (find_set(a) == find_set(b)) printf("true\n");
        else printf("false\n");
    }
}

void handle_C() {
    int a, root_val;
    if (scanf("%d", &a) == 1) {
        root_val = find_set(a);
        printf("%d\n", size_arr[root_val] - 1);
    }
}

int main() {
    int n, i;
    char command;
    char buffer[1024];

    if (scanf("%d", &n) != 1) return 0;

    parent = (int*)malloc(n * sizeof(int));
    size_arr = (int*)malloc(n * sizeof(int));
    stack = (Operation*)malloc(stack_capacity * sizeof(Operation));

    if (!parent || !size_arr || !stack) return 0;

    for (i = 0; i < n; i++) {
        parent[i] = i;
        size_arr[i] = 1;
    }

    while (scanf(" %c", &command) == 1) {
        if (command == 'U') handle_U();
        else if (command == 'E') handle_E();
        else if (command == 'C') handle_C();
        else if (command == 'Z') undo();
        else if (command == '#') {
            printf("#");
            if (fgets(buffer, sizeof(buffer), stdin)) printf("%s", buffer);
        }
        else if (command == 'X') break;
    }

    free(parent);
    free(size_arr);
    free(stack);
    return 0;
}