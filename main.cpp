#include "app.h"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream ss(line);
    std::vector<std::string> tokens;
    std::string token;

    while (ss >> token)
      tokens.push_back(token);

    if (tokens.empty())
      continue;

    std::string cmd = tokens[0];

    if (cmd == "cd") {
      if (tokens.size() < 2) {
        std::cout << "cd: missing argument\n";
      } else {
        std::string path = interactive_cd();
        std::cout << "\033[2;90mChanging path to: " << path << "\033[0m\n";
      }
    } else {
      std::cout << "unknown command: " << cmd << "\n";
    }
  }

  return 0;
}
