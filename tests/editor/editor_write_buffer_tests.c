#define _GNU_SOURCE
#define _POSIX_C_SOURCE 200809L
#include "../../src/editor.h"
#include "../test_editor.h"
#include <sys/mman.h>
#include <stdio.h>
#include <criterion/criterion.h>
#include <criterion/internal/new_asserts.h>
#include <unistd.h>

Test(editor_write_buffer, tmp, .init = test_editor_create,
     .fini = test_editor_destroy) {
    int fd = memfd_create("test_fd", MFD_CLOEXEC);

    if (fd == -1) 
        cr_fail("memfd_create failed");

    test_editor->buffer.rows[0].contents[0] = 'A';

    editor_write_buffer(test_editor, fd);

    FILE *fp = fdopen(fd, "r");

    if (!fp)
        cr_fail("fdopen failed");

    char *line = NULL;
    size_t len = 0;
    ssize_t nread = getline(&line, &len, fp);

    if (nread == -1) 
        cr_fail("getline failed");

    cr_assert(eq(str, line, "A"));

    free(line);
    fclose(fp);
    close(fd);
}
