#pragma once

#include <string>
#include <termios.h>

// Sets terminal to raw mode (no echo, no line buffering)
void set_raw_mode(struct termios &original);

// Restores terminal to its original state
void restore_terminal(const struct termios &original);

// Searches recursively from CWD for a directory matching the query.
// Clears query on match.
void search_directory(std::string &query);

// Incrementally builds a path string from raw keystrokes,
// lowercases it, and searches on each character.
// Returns the final matched path.
std::string interactive_cd();
