#include "buffer.h"
#include "row.h"

static const int INITIAL_ROW_LENGTH = 100;

void buffer_init(struct Buffer *buffer) {
    for (int i = 0; i < INITIAL_ROW_LENGTH; i++)
        row_init(&buffer->rows[i]);
}
