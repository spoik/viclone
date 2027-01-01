#ifndef EDITOR_CURSOR_COMMANDS_H
#define EDITOR_CURSOR_COMMANDS_H

#include "editor.h"

void editor_move_cursor_right(struct Editor *editor);
void editor_move_cursor_left(struct Editor *editor);
void editor_move_cursor_down(struct Editor *editor);
void editor_move_cursor_up(struct Editor *editor);

#endif
