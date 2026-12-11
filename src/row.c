#include "row.h"
#include <stdlib.h>

static const int ROW_INITIAL_LENGTH = 100;

int row_init(struct Row *row) {
    row->contents = malloc(ROW_INITIAL_LENGTH * sizeof(char));

    if (row->contents == NULL)
        return 1;

    return 0;
}
