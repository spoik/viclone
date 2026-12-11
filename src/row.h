#ifndef ROW_H
#define ROW_H

struct Row {
    int length;
    char *contents;
};

int row_init(struct Row *row);
#endif
