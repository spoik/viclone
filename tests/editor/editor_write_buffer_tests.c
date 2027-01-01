#define _GNU_SOURCE
#define _POSIX_C_SOURCE 200809L
#include "editor.h"
#include "test_editor.h"
#include <sys/mman.h>
#include <criterion/criterion.h>
#include <criterion/internal/new_asserts.h>
#include <unistd.h>

int test_fd;

static int create_memfd(void) {
    int fd = memfd_create("test_fd", MFD_CLOEXEC);

    if (fd == -1) 
        cr_fail("memfd_create failed");

    return fd;
}

static void setup(void) {
    test_editor_create_replace_mode();
    test_fd = create_memfd();
}

static void teardown(void) {
    close(test_fd);
    test_editor_destroy();
}

static void editor_parse_inputs(struct Editor* editor, const char* inputs) {
    int length = strlen(inputs);

    for (int i=0; i<length; i++)
        editor_parse_input(editor, inputs[i]);
}

static int subject(void) {
    int buffer_size = editor_write_buffer(test_editor, test_fd);

    // Assert
    lseek(test_fd, 0, SEEK_SET);

    return buffer_size;
}

static int compare_buffer(const char *actual, const char* expected, int buffer_size) {
    return memcmp(actual, expected, buffer_size) == 0;
}

// Used for debugging
//
// static void print_char_escaped(char c) {
//     switch(c) {
//         case '\x1b':
//             printf("\\x1b");
//             break;
//         case '\n':
//             printf("\\n");
//             break;
//         case '\0':
//             printf("\\0");
//             break;
//         default:
//             putchar(c);
//     }
// }

// Print the str to STDOUT escaping special characters like \n an \0.
// static void print_escape_term(char *str, size_t size) {
//     for(int i=0; i < (int)size; i++) {
//         print_char_escaped(str[i]);
//     }
// }

Test(editor_write_buffer, one_character, .init = setup,
     .fini = teardown) {
    // Setup
    editor_parse_input(test_editor, 'A');

    // Subject
    int buffer_size = subject();

    // Assert
    char fd_contents[buffer_size];
    read(test_fd, fd_contents, buffer_size);

    char *expected = "A\n\0\x1b[1;2H";
    cr_assert(compare_buffer(fd_contents, expected, buffer_size), "Buffer contents do not match.");
}

Test(editor_write_buffer, multiple_characters, .init = setup,
     .fini = teardown) {
    // Setup
    editor_parse_inputs(test_editor, "ABC");

    // Subject
    int buffer_size = subject();

    // Assert
    char fd_contents[buffer_size];
    read(test_fd, fd_contents, buffer_size);

    char expected[] = "ABC\n\0\x1b[1;4H";
    cr_assert(compare_buffer(fd_contents, expected, buffer_size), "Buffer contents do not match.");
}

Test(editor_write_buffer, newline, .init = setup,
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

Test(editor_write_buffer, multiple_newlines, .init = setup,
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
