// main.cpp
//
// Write main() in this file. It must:
//   - read the command line (Section 7 of the handout),
//   - read and parse the input file, calling appendNode once per line (Section 6),
//   - sort the list, remove duplicates, print the full or filtered list,
//     and free the list (Sections 3, 4, and 8),
//   - print the exact error messages in Section 8 to std::cerr and return 1 on errors.
//
// You may add helper functions in this file. Mark each one `static` and define
// it above the function that uses it. Do not add anything to movies.h.
//
// Allowed headers: <string>, <iostream>, <fstream>, <sstream>,
// <cstring>, <cstdlib>, and "movies.h".

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include "movies.h"

// Helps clean strins from carriage returns, spaces, tabs, and other formatters
static std::string trim(const std::string& s) {
  size_t start = s.find_first_not_of(" \t\r\n");
  if (start == std::string::npos) {
    return "";
  }

  size_t end = s.find_last_not_of(" \t\r\n");
  return s.substr(start, end - start + 1);
}

int main(int argc, char* argv[]) {
    // TODO
    if (argc < 2) {
      std::cerr << "Usage: <input_file> [--year <year> |--actor \"<name>\" |--title \"<title>\"]\n";
      return 1;
    }


    if (argc == 3 || argc > 4) {
      std::cerr << "Error: invalid arguments\n";
        return 1;
    }


    std::string option = "";
    std::string val = "";

    if (argc == 4) {
      option = argv[2];
      val = argv[3];

      if (option != "--year" && option != "--actor" && option != "--title") {
        std::cerr << "Error: invalid arguements\n";
        return 1;
      }
    }


    std::ifstream infile(argv[1]);
    if (!infile.is_open()) {
      std::cerr << "Error: cannot open file\n";
      return 1;
    }


    MovieList list;
    std::string line;
    while (std::getline(infile, line)) {
      if (trim(line).empty()) {
        continue;
      }

      std::stringstream ss(line);
      std::string yearText, title, actor;
      std::getline(ss, yearText, '|');
      std::getline(ss, title, '|');
      std::getline(ss, actor);


      int year = 0;
      try {
        year = std::stoi(trim(yearText));
      } catch (...) {
        year = 0;
      }


      Movie m{year, trim(title), trim(actor)};
      appendNode(list, m);

    }
    infile.close();


    sortList(list);
    removeDuplicates(list);


    if (argc == 2) {
      printList(list);
    } else if (argc == 4) {
        if (option == "--year") {
          int queryYear = 0;

          try {
            queryYear = std::stoi(val);
          } catch (...) {
              queryYear = 0;
          }

          printFiltered(list, queryYear, "", "");
        } else if (option == "--actor") {
            printFiltered(list, 0, val, "");
        } else if (option == "--title") {
            printFiltered(list, 0, "", val);
        }
    }


    clearList(list);
    return 0;
}
