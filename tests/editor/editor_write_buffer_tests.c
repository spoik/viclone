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

static void editor_parse_inputs(struct Editor* editor, char* inputs) {
    int length = strlen(inputs);

    for (int i=0; i<length; i++)
        editor_parse_input(editor, inputs[i]);
}

static int subject() {
    int buffer_size = editor_write_buffer(test_editor, test_fd);

    // Assert
    lseek(test_fd, 0, SEEK_SET);

    return buffer_size;
}

static int compare_buffer(char *actual, char* expected, int buffer_size) {
    return memcmp(actual, expected, buffer_size) == 0;
}

Test(editor_write_buffer_one_character, tmp, .init = setup,
     .fini = teardown) {
    // Setup
    editor_parse_input(test_editor, 'A');

    // Subject
    int buffer_size = subject();

    // Assert
    char fd_contents[buffer_size];
    read(test_fd, fd_contents, buffer_size);

    char *expected = "A\n\0\x1b[2;1H";
    cr_assert(compare_buffer(fd_contents, expected, buffer_size), "Buffer contents do not match.");
}

Test(editor_write_buffer_multiple_characters, tmp, .init = setup,
     .fini = teardown) {
    // Setup
    editor_parse_inputs(test_editor, "ABC");

    // Subject
    int buffer_size = subject();

    // Assert
    char fd_contents[buffer_size];
    read(test_fd, fd_contents, buffer_size);

    char *expected = "ABC\n\0\x1b[4;1H";
    cr_assert(compare_buffer(fd_contents, expected, buffer_size), "Buffer contents do not match.");
}

Test(editor_write_buffer_newline, tmp, .init = setup,
     .fini = teardown) {
    // Setup
    editor_parse_inputs(test_editor, "AB\nC");

    // Subject
    int buffer_size = subject();

    // Assert
    char fd_contents[buffer_size];
    read(test_fd, fd_contents, buffer_size);

    char *expected = "AB\nC\n\0\x1b[2;2H";
    cr_assert(compare_buffer(fd_contents, expected, buffer_size), "Buffer contents do not match.");
}

Test(editor_write_buffer_multiple_newlines, tmp, .init = setup,
     .fini = teardown) {
    // Setup
    editor_parse_inputs(test_editor, "AB\nC\nD\nE");

    // Subject
    int buffer_size = subject();

    // Assert
    char fd_contents[buffer_size];
    read(test_fd, fd_contents, buffer_size);

    char *expected = "AB\nC\nD\nE\n\0\x1b[4;2H";
    cr_assert(compare_buffer(fd_contents, expected, buffer_size), "Buffer contents do not match.");
}
