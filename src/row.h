#ifndef ROW_H
#define ROW_H

struct Row {
    int length;
    char *contents;
};

int row_init(struct Row *row);
void row_deinit(struct Row *row);
#endif
