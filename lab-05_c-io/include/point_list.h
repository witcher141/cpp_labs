#ifndef POINT_LIST_H_
#define POINT_LIST_H_

#include "clist.h"

typedef struct point {
    int x, y;
    intrusive_node node;
} point;

void add_point(intrusive_list *list, int x, int y);
void remove_point(intrusive_list *list, int x, int y);
void remove_all_points(intrusive_list *list);

void print_point(intrusive_node *node, void *fmt);
void count_point(intrusive_node *node, void *cnt);

void load_text(intrusive_list *list, const char *filename);
void save_text(intrusive_list *list, const char *filename);
void load_bin(intrusive_list *list, const char *filename);
void save_bin(intrusive_list *list, const char *filename);

#endif