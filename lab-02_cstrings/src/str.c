#include "str.h"

char *my_strcpy(char * restrict str_1, const char * restrict str_2) {
    char *str = str_1;
    while (*str_2 != '\0') {
        *str = *str_2;
        str++;
        str_2++;
    }
    *str = '\0';
    return str_1;
}
char *my_strcat(char * restrict str_1, const char * restrict str_2) {
    char *str = str_1;
    
    while (*str != '\0') {
        str++;
    }
    while (*str_2 != '\0') {
        *str = *str_2;
        str++;
        str_2++;
    }
    *str = '\0';
    
    return str_1;
}
int my_strcmp(const char *str_1, const char *str_2) {
    while (*str_1 == *str_2 && *str_1 != '\0') {
        str_1++;
        str_2++;
    }
    if (*str_1 == '\0' && *str_2 == '\0') {
        return 0;
    }
    return (*str_1 > *str_2) ? 1 : -1;
}
int my_strlen(const char *str) {
    const char *p = str;
    while (*p != '\0') {
        p++;
    }
    return p - str;
}