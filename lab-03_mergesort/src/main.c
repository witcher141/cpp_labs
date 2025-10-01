#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mergesort.h"

static int int_cmp(const void *a, const void *b) {
    int ia = *(const int*)a;
    int ib = *(const int*)b;
    if (ia < ib) return -1;
    if (ia > ib) return 1;
    return 0;
}

static int char_cmp(const void *a, const void *b) {
    unsigned char ca = *(const unsigned char*)a;
    unsigned char cb = *(const unsigned char*)b;
    if (ca < cb) return -1;
    if (ca > cb) return 1;
    return 0;
}

static int str_cmp(const void *a, const void *b) {
    const char *const *sa = (const char *const *)a;
    const char *const *sb = (const char *const *)b;
    return strcmp(*sa, *sb);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("\n");
        return 0;
    }

    const char *type = argv[1];
    size_t n = (argc >= 3) ? (size_t)(argc - 2) : 0;

    if (strcmp(type, "int") == 0) {
        int *arr = NULL;
        if (n > 0) {
            arr = malloc(n * sizeof(int));
            if (!arr) { printf("Error: memory allocation failed.\n"); return 1; }
            for (size_t i = 0; i < n; ++i) arr[i] = atoi(argv[2 + i]);
        }

        if (n > 0) {
            if (mergesort(arr, n, sizeof(int), int_cmp) != 0) {
                free(arr);
                printf("Error: memory allocation failed.\n");
                return 1;
            }
        }

        if (n == 0) { printf("\n"); free(arr); return 0; }
        for (size_t i = 0; i < n; ++i) {
            if (i) printf(" ");
            printf("%d", arr[i]);
        }
        printf("\n");
        free(arr);

    } else if (strcmp(type, "char") == 0) {
        unsigned char *arr = NULL;
        if (n > 0) {
            arr = malloc(n * sizeof(unsigned char));
            if (!arr) { printf("Error: memory allocation failed.\n"); return 1; }
            for (size_t i = 0; i < n; ++i) arr[i] = (unsigned char)argv[2 + i][0];
        }

        if (n > 0) {
            if (mergesort(arr, n, sizeof(unsigned char), char_cmp) != 0) {
                free(arr);
                printf("Error: memory allocation failed.\n");
                return 1;
            }
        }

        if (n == 0) { printf("\n"); free(arr); return 0; }
        for (size_t i = 0; i < n; ++i) {
            if (i) printf(" ");
            printf("%c", arr[i]);
        }
        printf("\n");
        free(arr);

    } else if (strcmp(type, "str") == 0) {
        char **arr = NULL;
        if (n > 0) {
            arr = malloc(n * sizeof(char *));
            if (!arr) { printf("Error: memory allocation failed.\n"); return 1; }
            for (size_t i = 0; i < n; ++i) arr[i] = argv[2 + i];
        }

        if (n > 0) {
            if (mergesort(arr, n, sizeof(char*), str_cmp) != 0) {
                free(arr);
                printf("Error: memory allocation failed.\n");
                return 1;
            }
        }

        if (n == 0) { printf("\n"); free(arr); return 0; }
        for (size_t i = 0; i < n; ++i) {
            if (i) printf(" ");
            printf("%s", arr[i]);
        }
        printf("\n");
        free(arr);
    }   
    return 0;
}