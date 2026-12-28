#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <termios.h>

#define VERSION "0.1.0"
#define MAX_INPUT 256
#define MAX_ARGS 64
#define HISTORY_SIZE 100

/* Command history */
int read_command(char *buffer, size_t size) {
    static char history[HISTORY_SIZE][MAX_INPUT];
    static int history_count = 0;

    struct termios oldt, newt;

    /* Fallback for non-interactive input */
    if (!isatty(STDIN_FILENO)) {
        if (fgets(buffer, size, stdin) == NULL)
            return 0;

        buffer[strcspn(buffer, "\n")] = '\0';
        return 1;
    }

    if (tcgetattr(STDIN_FILENO, &oldt) == -1) {
        perror("tcgetattr");
        return -1;
    }

    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    newt.c_cc[VMIN] = 1;
    newt.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &newt) == -1) {
        perror("tcsetattr");
        return -1;
    }

    size_t len = 0;
    int history_pos = history_count;

    buffer[0] = '\0';

    printf("GAMINGDOS> ");
    fflush(stdout);

    while (1) {
        char c;

        if (read(STDIN_FILENO, &c, 1) != 1) {
            tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
            return 0;
        }

        /* Enter */
        if (c == '\n' || c == '\r') {
            buffer[len] = '\0';
            printf("\n");
            break;
        }

        /* Ctrl + D */
        else if (c == 4 && len == 0) {
            tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
            printf("\n");
            return 0;
        }

        /* Backspace */
        else if (c == 127 || c == 8) {
            if (len > 0) {
                len--;
                buffer[len] = '\0';
                printf("\b \b");
                fflush(stdout);
            }
        }

        /* Arrow keys */
        else if (c == 27) {
            char seq[16];
            int seq_len = 0;
            char next;

            if (read(STDIN_FILENO, &next, 1) != 1)
                continue;

            if (next != '[' && next != 'O')
                continue;

            /* Read the complete escape sequence */
            while (seq_len < (int)sizeof(seq)) {
                if (read(STDIN_FILENO, &seq[seq_len], 1) != 1)
                    break;

                unsigned char ch = (unsigned char)seq[seq_len];
                seq_len++;

                if (ch >= 0x40 && ch <= 0x7E)
                    break;
            }

            /* Only normal Up and Down arrows */
            if (seq_len == 1 && seq[0] == 'A') {
                if (history_pos > 0) {
                    history_pos--;
                    strcpy(buffer, history[history_pos]);
                }
            }

            else if (seq_len == 1 && seq[0] == 'B') {
                if (history_pos < history_count) {
                    history_pos++;

                    if (history_pos == history_count)
                        buffer[0] = '\0';
                    else
                        strcpy(buffer, history[history_pos]);
                }
            }

            else {
                continue;
            }

            len = strlen(buffer);

            printf("\r\033[2K");
            printf("GAMINGDOS> %s", buffer);
            fflush(stdout);
        }

        /* Normal characters */
        else if (isprint((unsigned char)c) && len < size - 1) {
            buffer[len++] = c;
            buffer[len] = '\0';

            putchar(c);
            fflush(stdout);
        }
    }

    /* Restore normal terminal settings */
    if (tcsetattr(STDIN_FILENO, TCSANOW, &oldt) == -1)
        perror("tcsetattr");

    /* Save command to history */
    if (len > 0) {
        if (history_count < HISTORY_SIZE) {
            strcpy(history[history_count], buffer);
            history_count++;
        }
        else {
            memmove(history[0], history[1],
                    (HISTORY_SIZE - 1) * MAX_INPUT);

            strcpy(history[HISTORY_SIZE - 1], buffer);
        }
    }

    return 1;
}

/* Help menu */
void show_help(void) {
    printf("\nGAMING DOS COMMANDS\n");
    printf("-------------------\n");
    printf("HELP            - Show available commands\n");
    printf("CLEAR           - Clear the screen\n");
    printf("VERSION         - Show system version\n");
    printf("CD              - Show current directory\n");
    printf("CD [directory]  - Change directory\n");
    printf("EXIT            - Exit GAMING DOS shell\n\n");
    printf("Other Linux commands are also supported.\n\n");
}

/* Main shell */
int main(void) {
    char input[MAX_INPUT];

    printf("\nGAMING DOS [Version %s]\n", VERSION);
    printf("Type HELP to see available commands.\n\n");

    while (1) {
        char *args[MAX_ARGS];
        int argc = 0;

        if (read_command(input, sizeof(input)) <= 0) {
            break;
        }

        char *token = strtok(input, " \t");

        while (token != NULL && argc < MAX_ARGS - 1) {
            args[argc++] = token;
            token = strtok(NULL, " \t");
        }

        args[argc] = NULL;

        if (argc == 0) {
            continue;
        }

        if (strcasecmp(args[0], "HELP") == 0) {
            show_help();
        }

        else if (strcasecmp(args[0], "CLEAR") == 0) {
            printf("\033[2J\033[H");
            fflush(stdout);
        }

        else if (strcasecmp(args[0], "VERSION") == 0) {
            printf("GAMING DOS [Version %s]\n", VERSION);
        }

        else if (strcasecmp(args[0], "EXIT") == 0) {
            printf("Exiting GAMING DOS shell.\n");
            break;
        }

        else if (strcasecmp(args[0], "CD") == 0) {
            if (argc == 1) {
                char cwd[4096];

                if (getcwd(cwd, sizeof(cwd)) != NULL) {
                    printf("%s\n", cwd);
                }
                else {
                    perror("cd");
                }
            }

            else if (argc == 2) {
                if (chdir(args[1]) != 0) {
                    perror("cd");
                }
            }

            else {
                printf("Usage: CD [directory]\n");
            }
        }

        else {
            pid_t pid = fork();

            if (pid < 0) {
                perror("fork");
                continue;
            }

            if (pid == 0) {
                execvp(args[0], args);
                perror("Command failed");
                _exit(127);
            }

            int status;

            while (waitpid(pid, &status, 0) < 0) {
                if (errno != EINTR) {
                    perror("waitpid");
                    break;
                }
            }
        }
    }

    return 0;
}
