#include <stdlib.h>
#include "mergesort.h"

static void copy_bytes(void *dst, const void *src, size_t n) {
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;
    for (size_t i = 0; i < n; i++) {
        d[i] = s[i];
    }
}

static void mergesort_rec(
    unsigned char *arr,
    size_t left,
    size_t right,
    size_t es,
    int (*cmp)(const void *, const void *),
    unsigned char *buf
) {
    if (right - left <= 1) {
        return;
    }

    size_t mid = left + (right - left) / 2;
    mergesort_rec(arr, left, mid, es, cmp, buf);
    mergesort_rec(arr, mid, right, es, cmp, buf);

    size_t i = left;
    size_t j = mid;
    size_t k = 0;

    while (i < mid && j < right) {
        if (cmp(arr + i * es, arr + j * es) <= 0) {
            copy_bytes(buf + k * es, arr + i * es, es);
            i++;
        } else {
            copy_bytes(buf + k * es, arr + j * es, es);
            j++;
        }
        k++;
    }

    while (i < mid) {
        copy_bytes(buf + k * es, arr + i * es, es);
        i++;
        k++;
    }

    while (j < right) {
        copy_bytes(buf + k * es, arr + j * es, es);
        j++;
        k++;
    }

    for (size_t t = 0; t < k; t++) {
        copy_bytes(arr + (left + t) * es, buf + t * es, es);
    }
}

int mergesort(
    void *array,
    size_t elements,
    size_t element_size,
    int (*comparator)(const void *, const void *)
) {
    if (elements < 2) {
        return 0;
    }
    if (!array || !comparator || element_size == 0) {
        return 0;
    }

    unsigned char *arr = (unsigned char *)array;
    unsigned char *buf = malloc(elements * element_size);
    if (!buf) {
        return -1;
    }

    mergesort_rec(arr, 0, elements, element_size, comparator, buf);

    free(buf);
    return 0;
}
