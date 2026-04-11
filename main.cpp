#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <iostream>
#include <termios.h>
#include <unistd.h>
#include <vector>

namespace fs = std::filesystem;
// Improve the file searching algorithm
void search_directory(std::string &query) {
  fs::path root = ".";

  for (const fs::directory_entry &entry :
       fs::recursive_directory_iterator(root)) {
    if (entry.is_directory()) {
      if (entry.path().filename().string().find(query) != std::string::npos) {
        std::cout << entry.path() << std::endl;

        std::cout << "Path is: " << entry.path().filename().string()
                  << std::endl;
        query.clear();
      } else {
      }
    }
  }
}

int main() {
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream ss(line);
    std::vector<std::string> tokens;
    std::string token;

    while (ss >> token) {
      tokens.push_back(token);

      if (tokens.empty())
        continue;
    }

    std::string cmd = tokens[0];
    if (cmd == "cd") {
      if (tokens.size() < 2) {
        std::cout << "cd: missing argument \n";
      } else {
        std::string path;
        while (1) {
          struct termios t;
          tcgetattr(STDIN_FILENO, &t);

          t.c_lflag &= ~(ICANON | ECHO);
          tcsetattr(STDIN_FILENO, TCSANOW, &t);
          printf("Raw mode: type a char (no Enter needed): ");

          fflush(stdout);
          char c = getchar();
          printf("\nYou typed: %c\n", c);
          path += c;
          std::transform(path.begin(), path.end(), path.begin(),
                         [](unsigned char c) { return std::tolower(c); });
          search_directory(path);
        }
        std::cout << "\033[2;90m" << "Changing the path to:" << path
                  << "\033[0m" << std::endl;
      }
    } else {
      std::cout << "unknown command: " << cmd << "\n";
    }
  }

  return 0;
}
