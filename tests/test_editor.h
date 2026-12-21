#ifndef EDITOR_TEST
#define EDITOR_TEST

#include "../src/editor.h"

extern struct Editor *test_editor;

void test_editor_create(void);
void test_editor_create_command_mode(void);
void test_editor_create_replace_mode(void);
void test_editor_destroy(void);
#endif
