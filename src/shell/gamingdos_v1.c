#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define VERSION "0.1.0"
#define MAX_INPUT 256

void show_help(void) {
	printf("\nGAMING DOS COMMANDS\n");
	printf("-------------------\n");
	printf("HELP		- Show available commands\n");
	printf("CLEAR		- Clear the screen\n");
	printf("VERSION		- Show system version\n");
	printf("EXIT		- Exit GAMING DOS shell\n\n");
}
int main(void) {
	char input[MAX_INPUT];

	printf("\nGAMING DOS [Version %s]\n", VERSION);
	printf("Type HELP to see available commands. \n\n");

	while(1) {
		printf("GAMINGDOS> ");
		fflush(stdout);

		if (fgets(input, sizeof(input), stdin) == NULL) {
			break;
		}

		input[strcspn(input, "\n")] = '\0';
		for (int i=0; input[i]; i++) {
			input[i] = toupper((unsigned char)input[i]);
		}

		if (strcmp(input, "HELP") == 0) {
			show_help();
		}
		else if (strcmp(input, "CLEAR") == 0) {
			printf("\033[2J\033[H");
		}
		else if (strcmp(input, "VERSION") == 0) {
			printf("GAMING DOS [Version %s]\n", VERSION);
		}
		else if (strcmp(input, "EXIT") == 0) {
			printf("Exiting GAMING DOS shell.\n");
			break;
		}
		else if (strlen(input) == 0) {
			continue;
		}
		else {
			printf("Unknown command: %s\n", input);
			printf("Type HELP for available commands.\n");
		}
	}
	return 0;
}
