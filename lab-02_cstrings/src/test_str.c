#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "str.h"

void test_strcpy() {
    char src[] = "Hello";
    char dst1[20], dst2[20];

    my_strcpy(dst1, src);
    strcpy(dst2, src);

    assert(strcmp(dst1, dst2) == 0);
}

void test_strcat() {
    char s1[50] = "Hello";
    char s2[50] = "Hello";
    const char *suffix = " World";

    my_strcat(s1, suffix);
    strcat(s2, suffix);

    assert(strcmp(s1, s2) == 0);
}

void test_strcmp() {
    assert(my_strcmp("abc", "abc") == 0);
    assert(my_strcmp("abc", "abd") < 0);
    assert(my_strcmp("abd", "abc") > 0);
    assert(my_strcmp("", "") == 0);
    assert(my_strcmp("a", "") > 0);
    assert(my_strcmp("", "a") < 0);
}

void test_strlen() {
    assert(my_strlen("Hello") == strlen("Hello"));
    assert(my_strlen("") == 0);
    assert(my_strlen("abcd") == 4);
}

void run_all_tests() {
    test_strcpy();
    test_strcat();
    test_strcmp();
    test_strlen();
    printf("Все тесты пройдены!\n");
}