#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "point_list.h"

static int write_3bytes(FILE *f, int value);
static int read_3bytes(FILE *f, int *value);

void add_point(intrusive_list *list, int x, int y) {
    if (!list) return;
    point *p = malloc(sizeof(point));
    if (!p) return;
    p->x = x;
    p->y = y;
    add_node(list, &p->node);
}

void remove_point(intrusive_list *list, int x, int y) {
    if (!list) return;
    intrusive_node *cur = list->head.next;
    while (cur != &list->head) {
        point *p = container_of(cur, point, node);
        cur = cur->next;
        if (p->x == x && p->y == y) {
            remove_node(list, &p->node);
            free(p);
        }
    }
}

void remove_all_points(intrusive_list *list) {
    if (!list) return;
    intrusive_node *cur = list->head.next;
    while (cur != &list->head) {
        point *p = container_of(cur, point, node);
        cur = cur->next;
        remove_node(list, &p->node);
        free(p);
    }
}

void print_point(intrusive_node *node, void *fmt) {
    point *p = container_of(node, point, node);
    printf((char*)fmt, p->x, p->y);
}

void count_point(intrusive_node *node, void *cnt) {
    (void)node;
    int *c = cnt;
    (*c)++;
}

void load_text(intrusive_list *list, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return;
    int x, y;
    while (fscanf(f, "%d %d", &x, &y) == 2) {
        add_point(list, x, y);
    }
    fclose(f);
}

void save_text(intrusive_list *list, const char *filename) {
    if (!list) return;
    FILE *f = fopen(filename, "w");
    assert(f && "Не удалось открыть файл для записи");
    intrusive_node *cur = list->head.next;
    while (cur != &list->head) {
        point *p = container_of(cur, point, node);
        int res = fprintf(f, "%d %d\n", p->x, p->y);
        assert(res >= 0 && "Ошибка при записи в текстовый файл");
        cur = cur->next;
    }
    fclose(f);
}

static int write_3bytes(FILE *f, int value) {
    unsigned char buf[3];
    buf[0] = value & 0xFF;
    buf[1] = (value >> 8) & 0xFF;
    buf[2] = (value >> 16) & 0xFF;
    size_t written = fwrite(buf, 1, 3, f);
    return (written == 3) ? 0 : -1;
}

static int read_3bytes(FILE *f, int *value) {
    unsigned char buf[3];
    if (fread(buf, 1, 3, f) != 3) return -1;
    *value = buf[0] | (buf[1] << 8) | (buf[2] << 16);
    if (*value & (1 << 23)) {
        *value |= ~((1 << 24) - 1);
    }
    return 0;
}

void save_bin(intrusive_list *list, const char *filename) {
    if (!list) return;
    FILE *f = fopen(filename, "wb");
    assert(f && "Не удалось открыть файл для записи");
    intrusive_node *cur = list->head.next;
    while (cur != &list->head) {
        point *p = container_of(cur, point, node);
        int res1 = write_3bytes(f, p->x);
        int res2 = write_3bytes(f, p->y);
        assert((res1 == 0 && res2 == 0) && "Ошибка при записи 3 байт в бинарный файл");
        cur = cur->next;
    } 
    fclose(f);
}

void load_bin(intrusive_list *list, const char *filename) {
    if (!list) return;
    FILE *f = fopen(filename, "rb");
    assert(f && "Не удалось открыть бинарный файл для чтения");
    int x, y;
    while (read_3bytes(f, &x) == 0 && read_3bytes(f, &y) == 0) {
        add_point(list, x, y);
    }
    fclose(f);
}