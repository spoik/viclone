#include "buffer.h"
#include "row.h"

static const int INITIAL_ROW_LENGTH = 100;

int buffer_init(struct Buffer *buffer) {
    buffer->row_length = INITIAL_ROW_LENGTH;
    for (int i = 0; i < buffer->row_length; i++) {
        int result = row_init(&buffer->rows[i]);

        if (result != 0)
            return result;
    }

    return 0;
}

void buffer_deinit(struct Buffer *buffer) {
    for (int i = 0; i < buffer->row_length; i++)
        row_deinit(&buffer->rows[i]);
}
