#include "clist.h"

void init_list(intrusive_list *list) {
    list->head.next = &list->head;
    list->head.prev = &list->head;
}

void add_node(intrusive_list *list, intrusive_node *node) {
    node->next = list->head.next;
    node->prev = &list->head;
    list->head.next->prev = node;
    list->head.next = node;
}

void remove_node(intrusive_list *list, intrusive_node *node) {
    if (node == &list->head) return;
    node->prev->next = node->next;
    node->next->prev = node->prev;
}

int get_length(intrusive_list *list) {
    int count = 0;
    intrusive_node *cur = list->head.next;
    while (cur != &list->head) {
        count++;
        cur = cur->next;
    }
    return count;
}