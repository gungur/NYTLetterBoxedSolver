# Letter Boxed Solver

## Overview
This project implements a programmatic solver for the New York Times puzzle **Letter Boxed**. The program checks solutions to the Letter Boxed game by validating words against a dictionary and ensuring they adhere to the game's rules.

## Project Structure
```
project-root/
│
├── letter-boxed.c      # Main C implementation file
├── README.md           # Project documentation (this file)
├── run-tests.sh        # Testing script for the project
├── board1.txt          # Example board file (for testing)
└── tests/              # Directory containing test cases
    ├── 1.rc
    ├── 1.out
    ├── 1.err
    ├── 1.run
    ├── 1.desc
    └── ... (additional tests)
```

## Requirements
- **C Compiler**: GCC with C17 support (`-std=c17`)
- **Platform**: Linux lab machines (or any UNIX-based system with standard C libraries)
- **Compilation Flags**: `-std=c17 -O2 -Wall -Wextra -Werror -pedantic`

## Building the Project
1. Clone or download the project files to your local machine.
2. Compile the program using:
   ```bash
   gcc -std=c17 -O2 -Wall -Wextra -Werror -pedantic -o letter-boxed letter-boxed.c
   ```
   Alternatively, create a `Makefile` for easier compilation:
   ```makefile
   CC = gcc
   CFLAGS = -std=c17 -O2 -Wall -Wextra -Werror -pedantic
   TARGET = letter-boxed

   all: $(TARGET)

   $(TARGET): letter-boxed.c
        $(CC) $(CFLAGS) -o $@ $<

   clean:
        rm -f $(TARGET)
   ```
   Then run `make` to build.

## Usage
Run the program with a board file and a dictionary file as arguments:
```bash
./letter-boxed <board-file> <dictionary-file>
```
Example:
```bash
./letter-boxed board1.txt dict.txt
```
The program will read words from standard input (`STDIN`) until the board is solved, an error is encountered, or `EOF` is reached.

### Input Format
- **Board File**: One line per side of the board (e.g., `board1.txt` contains `rok`, `edn`, `lci`, `wfa`).
- **Dictionary File**: One word per line.
- **Solution Input**: Words entered via `STDIN`, one per line.

## Testing
The project includes a testing script `run-tests.sh` to validate the implementation.

### Running Tests
1. Navigate to the project directory.
2. Execute the testing script:
   ```bash
   ./run-tests.sh
   ```
   Use `./run-tests.sh -h` to see all options.

### Test Options
- `-h`: Show help message.
- `-v`: Verbose mode (print details for each test).
- `-t n`: Run only test `n`.
- `-c`: Continue running tests even after a failure.
- `-d testdir`: Use a custom test directory (default is `tests/`).
- `-s`: Skip one-time pre-test initialization.

## Implementation Details
### Key Features
- **Dynamic Memory Allocation**: Handles variable-sized boards, dictionaries, and input words.
- **Error Handling**: Validates board files, dictionary files, and user input against game rules.
- **Rule Enforcement**:
  - All letters on the board must be used at least once.
  - Words must be in the dictionary.
  - Consecutive words must share first/last letters.
  - Letters on the same side of the board cannot be used consecutively.

### Exit Codes and Messages
- `Invalid board`: Exit code 1 (e.g., duplicate letters or fewer than 3 sides).
- `Used a letter not present on the board`: Exit code 0.
- `Not all letters used`: Exit code 0.
- `Same-side letter used consecutively`: Exit code 0.
- `Word not found in dictionary`: Exit code 0.
- `First letter of word does not match last letter of previous word`: Exit code 0.
- `Correct`: Exit code 0 (solution is valid).

## Known Issues
- The current implementation does not fully validate whether all board letters are used in the solution (commented out in code).
- Some edge cases may not be handled (e.g., very large boards or dictionaries).

## Acknowledgments
- Assignment designed by John Shawger.
- Letter Boxed puzzle by The New York Times.

## Status
The implementation is partially complete. Key functionalities like board validation, dictionary checks, and input parsing are implemented, but some rules (e.g., ensuring all letters are used) are not fully functional. Additional work is needed to handle all game rules correctly.
