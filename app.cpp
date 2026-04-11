#include "app.h"

#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <iostream>
#include <termios.h>
#include <unistd.h>

namespace fs = std::filesystem;

void set_raw_mode(struct termios &original) {
  tcgetattr(STDIN_FILENO, &original);
  struct termios raw = original;
  raw.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

void restore_terminal(const struct termios &original) {
  tcsetattr(STDIN_FILENO, TCSANOW, &original);
}

void search_directory(std::string &query) {
  fs::path root = ".";
  for (const fs::directory_entry &entry :
       fs::recursive_directory_iterator(root)) {
    if (entry.is_directory()) {
      if (entry.path().filename().string().find(query) != std::string::npos) {
        std::cout << "Found: " << entry.path() << std::endl;
        std::cout << "Directory name: " << entry.path().filename().string()
                  << std::endl;
        query.clear();
        return;
      }
    }
  }
}

std::string interactive_cd() {
  struct termios original;
  set_raw_mode(original);

  std::string path;

  printf("Type directory name (char by char, no Enter needed): ");
  fflush(stdout);

  while (true) {
    char c = getchar();

    // Exit on Enter or Ctrl+C
    if (c == '\r' || c == '\n' || c == 3)
      break;

    path += c;
    std::transform(path.begin(), path.end(), path.begin(),
                   [](unsigned char ch) { return std::tolower(ch); });

    printf("\nTyped so far: %s\n", path.c_str());
    search_directory(path);

    // If query was cleared, a match was found
    if (path.empty())
      break;
  }

  restore_terminal(original);
  return path;
}
