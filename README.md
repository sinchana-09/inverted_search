# Inverted Search

A command-line Inverted Search engine written in C that indexes words across multiple text files using a hash table, allowing fast word lookups, database display, backup saving, and restoring saved states.

## Features

* **File Validation:** Validates command-line input files and skips missing or empty files before indexing.
* **Create Database:** Scans input text files, computes hash indices, and tracks file count and word frequency per file.
* **Display Database:** Prints all indexed words, hash indices, file counts, and word occurrences cleanly in the terminal.
* **Search Database:** Searches for a specific word and displays every file containing it along with its word count.
* **Save Database:** Exports the in-memory hash table to a backup text file.
* **Update Database:** Loads a previously saved backup file into an empty database session without re-scanning source text files.

## Project Structure

* `main.c` — Entry point, command-line argument handling, and menu loop.
* `file_validation.c` — Input file checks and validation logic.
* `create_database.c` — Parses files and builds the hash table and linked lists.
* `display.c` — Formats and prints the inverted index table.
* `search.c` — Looks up words and prints matching files and frequencies.
* `save.c` — Writes the database state to a backup file.
* `update.c` — Restores database entries from a saved backup file.
* `Makefile` — Automates compilation with `gcc` (`-Wall -g`).

## Build and Run

Compile the project using `make`:

make

Run the executable with your input text files:

./inverted_search file1.txt file2.txt file3.txt

## Menu Options

1. **Create Database** — Build the index from the provided input text files.
2. **Display Database** — View all indexed words, file counts, and word frequencies.
3. **Search Database** — Search for a word across indexed files.
4. **Save Database** — Save the current database to a backup file (for example, `backup.txt`).
5. **Update Database** — Load data from a saved backup file at the start of a session (before creating a database).
6. **Exit** — Quit the program.
