#include "buffer.h"
#include "row.h"

static const int INITIAL_ROWS_SIZE = 100;

int buffer_init(struct Buffer *buffer) {
    buffer->rows_size = INITIAL_ROWS_SIZE;
    buffer->row_length = 1;

    for (int i = 0; i < buffer->rows_size; i++) {
        int result = row_init(&buffer->rows[i]);

        if (result != 0)
            return result;
    }

    return 0;
}

void buffer_deinit(struct Buffer *buffer) {
    for (int i = 0; i < buffer->rows_size; i++)
        row_deinit(&buffer->rows[i]);
}

int buffer_rows_total_length(const struct Buffer *buffer) {
    int length = 0;

    for (int i = 0; i <= buffer->row_length; i++) {
        // + 1 for the newline output for each row.
        length += buffer->rows[i].length + 1;
    }

    return length;
}
