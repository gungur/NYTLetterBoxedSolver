
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>

#define MORE_LINES 1024
#define MORE_CHARS 1024

int main(int argc, char *argv[]) {
	// number of command line args check
	if (argc != 3) {
		exit(1);
	}	

	// reading board.txt
	FILE *board; 
	board = fopen(argv[1], "r");
	
	// null board is invalid
	if (board == NULL) {
		exit(1);
	}

	// dynamically allocated array setup
	char **lines;
	lines = malloc(sizeof(char *) * MORE_LINES);

	// size_t rather than int as it avoids negative values and can handle larger numbers
	size_t total_lines_read = 0;
	size_t total_chars_read = 0;
	char current_char;

	do {
		current_char = fgetc(board);

		// error reading board
		if (ferror(board)) {
			exit(1);
		}

		if (feof(board) == true) {

			if (total_chars_read != 0) {

				// reallocating exactly the amount of memory needed
				lines[total_lines_read] = realloc(lines[total_lines_read], total_chars_read + 1);
				lines[total_lines_read][total_chars_read] = '\0';

				total_lines_read++;
			}

			break; // because EOF
		}

		// initializing memory at start
		if (total_chars_read == 0) {
			lines[total_lines_read] = malloc(MORE_CHARS);
		}
			
		lines[total_lines_read][total_chars_read] = current_char;
		total_chars_read++;

		// hitting a newline means we must move onto the next line
		if (current_char == '\n') {
			lines[total_lines_read] = realloc(lines[total_lines_read], total_chars_read + 1);
			lines[total_lines_read][total_chars_read] = '\0';

			total_lines_read++;
			total_chars_read = 0; // resetting variable for next iteration

			// need more memory scenarios
			if (total_lines_read % MORE_LINES == 0) {
				size_t new_size = total_lines_read + MORE_LINES;
				lines = realloc(lines, sizeof(char *) * new_size);
			}
		} else if (total_chars_read % MORE_CHARS == 0) {
			size_t new_size = total_chars_read + MORE_CHARS;
			lines[total_lines_read] = realloc(lines[total_lines_read], new_size);
		}
		
	} while (true);

	lines = realloc(lines, sizeof(char *) * total_lines_read); // important to only use memory needed

	// the board needs at least 3 sides
	if (total_lines_read < 3) {
		printf("%s", "Invalid board\n");
		exit(1);
	}

	// putting all board characters in one string
	char *board_chars;
	board_chars = malloc(MORE_CHARS);
	size_t board_chars_index = 0;

	for (size_t i = 0; i < total_lines_read; i++) {
		for (size_t j = 0; j < strlen(lines[i]) - 1; j++) {
			board_chars[board_chars_index] = lines[i][j];
			board_chars_index++;

			if (board_chars_index % MORE_CHARS == 0) {
				size_t new_size = board_chars_index + MORE_CHARS;
				board_chars = realloc(board_chars, new_size);
			}
		}
	}

	board_chars = realloc(board_chars, board_chars_index + 1); // again, using only the memory required
	board_chars[board_chars_index] = '\0';
	board_chars_index++;

	// duplicate characters in board check
	for (size_t i = 0; i < strlen(board_chars); i++) {
		for (size_t j = i + 1; j < strlen(board_chars); j++) {
			if (board_chars[i] == board_chars[j]) {
				printf("%s", "Invalid board\n");
				exit(1);
			}
		}
	}

	// scanning 'solution' from stdin
	char *user_input;
	user_input = malloc(MORE_LINES);

	do {
		if (fgets(user_input, MORE_LINES, stdin) == NULL) {
			if (feof(stdin) == true) {
				break;
			}
    	}
		
		if (sizeof(user_input) % MORE_LINES == 0) {
			size_t new_size = sizeof(user_input) + MORE_LINES;
			user_input = realloc(user_input, new_size);
		}

	} while (true);

	// ensuring solution letters are on the board
	for (size_t i = 0; i < strlen(user_input) - 1; i++) {
		if (strchr(board_chars, user_input[i]) == NULL) {
			printf("%s", "Used a letter not present on the board\n");
			exit(0);
		}
	}

	// first character of a solution word must be the last letter of the previous word
	for (size_t i = 0; i < strlen(user_input) - 1; i++) {
		if (user_input[i] == '\n') {
			if (user_input[i+1] != EOF || user_input[i+1] != '\n') {
				if (user_input[i-1] != user_input[i+1]) {
					printf("%s", "First letter of word does not match last letter of previous word\n");
					exit(0);
				}
			}
		}
	}

	// used all board letters check > couldn't figure this out
	/* for (size_t i = 0; i < strlen(board_chars); i++) {
		if (board_chars[i] != '\n' || board_chars[i] != '\0') {
			if (strchr(user_input, board_chars[i]) == NULL) {
				printf("%s", "Not all letters used\n");
				exit(0);
			}
		}
	} */

	// freeing memory from arrays
	for (size_t i = 0; i < total_lines_read; i++) {
		free(lines[i]);
	}

	free(lines);
	free(board_chars);
	free(user_input);

	// important to close the file streams when done
	fclose(board);
	fclose(stdin);

	printf("%s", "Correct\n");
	return(0);
}
