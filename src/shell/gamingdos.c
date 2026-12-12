#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

#define VERSION "0.1.0"
#define MAX_INPUT 256
#define MAX_ARGS 64

void show_help(void) {
	printf("\nGAMING DOS COMMANDS\n");
	printf("-------------------\n");
	printf("HELP		- Show available commands\n");
	printf("CLEAR		- Clear the screen\n");
	printf("VERSION		- Show system version\n");
	printf("EXIT		- Exit GAMING DOS shell\n\n");
	printf("Other Liux commands are also supported.\n\n");
}
int main(void) {
	char input[MAX_INPUT];

	printf("\nGAMING DOS [Version %s]\n", VERSION);
	printf("Type HELP to see available commands. \n\n");

	while(1) {
		
		char *args[MAX_ARGS];
		int argc = 0;

		printf("GAMINGDOS> ");
		fflush(stdout);

		if (fgets(input, sizeof(input), stdin) == NULL) {
			break;
		}

		input[strcspn(input, "\n")] = '\0';
		
		char *token = strtok(input, " \t");

		while (token != NULL && argc < MAX_ARGS -1) {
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
		}
		else if (strcasecmp(args[0], "VERSION") == 0) {
			printf("GAMING DOS [Version %s]\n", VERSION);
		}
		else if (strcasecmp(args[0], "EXIT") == 0) {
			printf("Exitting GAMING DOS shell.\n");
			break;
		}
		else if (strcasecmp(args[0], "CD") ==0) {
			if(argc ==1) {
				char cwd[4096];
				
				if (getcwd(cwd, sizeof(cwd)) != NULL) {
				printf("%s\n", cwd);
			}	else {
				perror("cd");
			}
		}
		else if (argc == 2) {
			if(chdir(args[1]) != 0) {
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

			if(pid == 0) {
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
