#define _GNU_SOURCE
#define _POSIX_C_SOURCE 200809L
#include "editor.h"
#include "test_editor.h"
#include <sys/mman.h>
#include <criterion/criterion.h>
#include <criterion/internal/new_asserts.h>
#include <unistd.h>

int test_fd;

static int create_memfd() {
    int fd = memfd_create("test_fd", MFD_CLOEXEC);

    if (fd == -1) 
        cr_fail("memfd_create failed");

    return fd;
}

static void setup() {
    test_editor_create_replace_mode();
    test_fd = create_memfd();
}

static void teardown() {
    close(test_fd);
    test_editor_destroy();
}

Test(editor_write_buffer_simple, tmp, .init = setup,
     .fini = teardown) {
    // Setup
    char c = 'A';
    editor_parse_input(test_editor, &c);

    // Subject
    int buffer_size = editor_write_buffer(test_editor, test_fd);

    // Assert
    lseek(test_fd, 0, SEEK_SET);

    char fd_contents[buffer_size];
    read(test_fd, fd_contents, buffer_size);

    char *expected = "A\n\0\x1b[2;1H";
    cr_assert(strcmp(fd_contents, expected) == 0, "Buffer contents do not match.");
}
