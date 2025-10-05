#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mergesort.h"

static int int_cmp(const void *a, const void *b) {
    return *(const int*)a - *(const int*)b;
}

static int char_cmp(const void *a, const void *b) {
    return *(const unsigned char*)a - *(const unsigned char*)b;
}

static int str_cmp(const void *a, const void *b) {
    const char *const *sa = (const char *const *)a;
    const char *const *sb = (const char *const *)b;
    return strcmp(*sa, *sb);
}

static void print_int_array(int *arr, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", arr[i]);
    }
    printf("\n");
}

static void print_char_array(unsigned char *arr, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%c", arr[i]);
    }
    printf("\n");
}

static void print_str_array(char **arr, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%s", arr[i]);
    }
    printf("\n");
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
            if (!arr) {
                printf("Error: memory allocation failed.\n");
                return 1;
            }
            for (size_t i = 0; i < n; i++) {
                arr[i] = atoi(argv[2 + i]);
            }
        }

        if (n > 0) {
            if (mergesort(arr, n, sizeof(int), int_cmp) != 0) {
                free(arr);
                printf("Error: memory allocation failed.\n");
                return 1;
            }
        }

        if (n == 0) {
            printf("\n");
            free(arr);
            return 0;
        }

        print_int_array(arr, n);
        free(arr);

    } else if (strcmp(type, "char") == 0) {
        unsigned char *arr = NULL;
        if (n > 0) {
            arr = malloc(n * sizeof(unsigned char));
            if (!arr) {
                printf("Error: memory allocation failed.\n");
                return 1;
            }
            for (size_t i = 0; i < n; i++) {
                arr[i] = (unsigned char)argv[2 + i][0];
            }
        }

        if (n > 0) {
            if (mergesort(arr, n, sizeof(unsigned char), char_cmp) != 0) {
                free(arr);
                printf("Error: memory allocation failed.\n");
                return 1;
            }
        }

        if (n == 0) {
            printf("\n");
            free(arr);
            return 0;
        }

        print_char_array(arr, n);
        free(arr);

    } else if (strcmp(type, "str") == 0) {
        char **arr = NULL;
        if (n > 0) {
            arr = malloc(n * sizeof(char *));
            if (!arr) {
                printf("Error: memory allocation failed.\n");
                return 1;
            }
            for (size_t i = 0; i < n; i++) {
                arr[i] = argv[2 + i];
            }
        }

        if (n > 0) {
            if (mergesort(arr, n, sizeof(char*), str_cmp) != 0) {
                free(arr);
                printf("Error: memory allocation failed.\n");
                return 1;
            }
        }

        if (n == 0) {
            printf("\n");
            free(arr);
            return 0;
        }

        print_str_array(arr, n);
        free(arr);
    }

    return 0;
}
