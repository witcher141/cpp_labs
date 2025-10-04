#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "clist.h"

typedef struct point {
  int x, y;
  struct intrusive_node node;
} point;

void add_point(intrusive_list *list, int x, int y) {
     point *p = malloc(sizeof(point));
     p->x = x;
     p->y = y;
     add_node(list, &p->node);
}

void remove_point(intrusive_list *list, int x, int y) {
    intrusive_node *cur = list->head.next;
    while (cur != &list->head){
        point *p = container_of(cur, point, node);
        intrusive_node *next = cur->next;
        if (p->x == x && p ->y == y) {
            remove_node(list,cur);
            free(p);
        }
        cur = next;
    }
}

void show_all_points(intrusive_list *list) {
    intrusive_node *cur = list->head.next;
    while (cur != &list->head) {
        point *p = container_of(cur, point, node);
        printf("(%d %d)", p->x, p->y);
        if (cur->next != &list->head) {
            printf(" ");
        }
        cur = cur->next;
    }
    printf("\n");
}

void remove_all_points(intrusive_list *list) {
    intrusive_node *cur = list->head.next;
    while (cur != &list->head) {
        point *p = container_of(cur, point, node);
        intrusive_node *next = cur->next;
        remove_node(list, cur);
        free(p);
        cur = next;
    }
}

int main() {
    intrusive_list l;
    init_list(&l);

    char cmd[64];
    while (scanf("%63s", cmd) == 1) {
        if (strcmp(cmd, "add") == 0) {
            int x, y;
            scanf("%d %d", &x, &y);
            add_point(&l, x, y);
        } else if (strcmp(cmd, "rm") == 0) {
            int x, y;
            scanf("%d %d", &x, &y);
            remove_point(&l, x, y);
        } else if (strcmp(cmd, "print") == 0) {
            show_all_points(&l);
        } else if (strcmp(cmd, "rma") == 0) {
            remove_all_points(&l);
        } else if (strcmp(cmd, "len") == 0) {
            printf("%d\n", get_length(&l));
        } else if (strcmp(cmd, "exit") == 0) {
            remove_all_points(&l);
            break;
        } else {
            printf("Unknown command\n");
        }
    }

    return 0;
}
