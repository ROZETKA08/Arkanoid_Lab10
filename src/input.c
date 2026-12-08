#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

#include "input.h"

static struct termios saved_term; 
static int term_active = 0;       

static void on_sigint(int sig)
{
    (void)sig;
    if (term_active) {
        tcsetattr(STDIN_FILENO, TCSANOW, &saved_term);
        ssize_t r = write(STDOUT_FILENO, "\033[?25h\n", 7);
        (void)r;
    }
    _exit(130);
}

int input_init(void)
{
    fflush(stdout);   
    if (!isatty(STDIN_FILENO)) {
        return -1;
    }
    if (tcgetattr(STDIN_FILENO, &saved_term) != 0) {
        return -1;
    }

    struct termios raw = saved_term;
    raw.c_lflag &= ~(tcflag_t)(ICANON | ECHO);  
    raw.c_cc[VMIN] = 0;                       
    raw.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) != 0) {
        return -1;
    }

    term_active = 1;
    signal(SIGINT, on_sigint);
    ssize_t r = write(STDOUT_FILENO, "\033[?25l", 6);      
    (void)r;
    return 0;
}

void input_close(void)
{
    fflush(stdout);
    if (!term_active) {
        return;
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &saved_term);
    tcflush(STDIN_FILENO, TCIFLUSH);   
    ssize_t r = write(STDOUT_FILENO, "\033[?25h", 6);        
    (void)r;
    term_active = 0;
    signal(SIGINT, SIG_DFL);
}

int input_key(void)
{
    unsigned char c;
    if (read(STDIN_FILENO, &c, 1) != 1) {
        return KEY_NONE;
    }

    if (c == KEY_ESC) {
        unsigned char seq[2];
        if (read(STDIN_FILENO, &seq[0], 1) != 1) {
            return KEY_ESC;
        }
        if (read(STDIN_FILENO, &seq[1], 1) != 1) {
            return KEY_ESC;
        }
        if (seq[0] == '[') {
            if (seq[1] == 'D') return KEY_LEFT;
            if (seq[1] == 'C') return KEY_RIGHT;
        }
        return KEY_NONE;
    }
    return c;
}