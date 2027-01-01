#ifndef BUFFER_H
#define BUFFER_H

#include "row.h"

struct Buffer {
    int row_length;
    int rows_size;
    struct Row rows[100];
};

int buffer_init(struct Buffer *buffer);
void buffer_deinit(struct Buffer *buffer);
int buffer_rows_total_length(const struct Buffer *buffer);

#endif
