#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "clist.h"
#include "point_list.h"

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s (loadtext|loadbin) <infile> <actions...>\n", argv[0]);
        return 1;
    }

    intrusive_list list;
    init_list(&list);

    if (strcmp(argv[1], "loadtext") == 0) {
        load_text(&list, argv[2]);
    } else if (strcmp(argv[1], "loadbin") == 0) {
        load_bin(&list, argv[2]);
    } else {
        fprintf(stderr, "Unknown load command\n");
        return 1;
    }

    for (int i = 3; i < argc; i++) {
        if (strcmp(argv[i], "savetext") == 0 && i + 1 < argc) {
            save_text(&list, argv[++i]);
        } else if (strcmp(argv[i], "savebin") == 0 && i + 1 < argc) {
            save_bin(&list, argv[++i]);
        } else if (strcmp(argv[i], "print") == 0 && i + 1 < argc) {
            apply(&list, print_point, argv[++i]);
            printf("\n");
        } else if (strcmp(argv[i], "count") == 0) {
            int counter = 0;
            apply(&list, count_point, &counter);
            printf("%d\n", counter);
        } else {
            printf("Unknown action: %s\n", argv[i]);
        }
    }

    remove_all_points(&list);
    return 0;
}