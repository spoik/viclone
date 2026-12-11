#ifndef BUFFER_H
#define BUFFER_H

#include "row.h"

struct Buffer {
    int row_length;
    struct Row rows[100];
};

int buffer_init(struct Buffer *buffer);
void buffer_deinit(struct Buffer *buffer);

#endif
