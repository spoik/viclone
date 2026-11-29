#ifndef TERMINAL_H
#define TERMINAL_H

#define TERM_ALT_BUF_ON     "\x1b[?1049h"
#define TERM_ALT_BUF_OFF    "\x1b[?1049l"
#define TERM_CLEAR_SCREEN   "\x1b[2J"
#define TERM_CURSOR_HOME    "\x1b[H"
#define TERM_RESET_VIEW     TERM_CLEAR_SCREEN TERM_CURSOR_HOME

#define TERM_MOVE_CURSOR_LEFT "\x1b[1D"
#define TERM_MOVE_CURSOR_RIGHT "\x1b[1C"
#define TERM_MOVE_CURSOR_DOWN "\x1b[1B"
#define TERM_MOVE_CURSOR_UP "\x1b[1A"


void config_terminal(void);
void reset_terminal(void);
void reset_terminal_view(void);
void write_terminal_command(char*);

#endif
