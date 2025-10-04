#include "clist.h"

void init_list(intrusive_list *list) {
    list->head.next = &list->head;
    list->head.prev = &list->head;
}

void add_node(intrusive_list *list, intrusive_node *node) {
    node->prev = list->head.prev;
    node->next = &list->head;
    list->head.prev->next = node;
    list->head.prev = node;
}

void remove_node(intrusive_list *list, intrusive_node *node) {
    (void)list;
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

void apply(intrusive_list *list,
           void (*op)(intrusive_node *node, void *data),
           void *data) {
    intrusive_node *cur = list->head.next;
    while (cur != &list->head) {
        op(cur, data);
        cur = cur->next;
    }
}