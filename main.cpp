#include <cstring>
#include <fstream>
#include <iostream>

bool CheckInside(const char* target, char** arr, int n) {
  for (int i = 0; i < n; i++) {
    if (std::strcmp(target, arr[i])) {
      return true;
    }
  }
  return false;
}

int main(int argc, char** argv) {
  if (argc < 5 || !CheckInside("--word", argv, argc) ||
      !CheckInside("--file", argv, argc)) {
    std::cout << "Error";
    return 1;
  }

  char* word;
  char* path;

  for (int i = 1; i < argc; i++) {
    if (std::strcmp(argv[i], "--word") == 0) {
      if (i + 1 == argc || std::strcmp(argv[i + 1], "--word") == 0 ||
          std::strcmp(argv[i + 1], "--file") == 0) {
        std::cout << "Error";
        return 1;
      }
      word = argv[i + 1];
    }

    if (std::strcmp(argv[i], "--file") == 0) {
      if (i + 1 == argc || std::strcmp(argv[i + 1], "--word") == 0 ||
          std::strcmp(argv[i + 1], "--file") == 0) {
        std::cout << "Error";
        return 1;
      }
      path = argv[i + 1];
    }
  }

  std::ifstream f(path);
  if (!f) {
    std::cout << "No such file";
    return 1;
  }

  char c;
  int counter = 0;
  bool check_chars[255];

  for (int i = 0; i < 255; i++) {
    check_chars[i] = false;
  }

  while (f.get(c)) {
    if (c != ' ' && c != '\n') {
      check_chars[c] = true;
    } else {
      bool flag = true;
      for (int i = 0; i < std::strlen(word); i++) {
        if (!check_chars[word[i]]) {
          flag = false;
        }
      }
      if (flag) {
        counter++;
      }
      for (int i = 0; i < 255; i++) {
        check_chars[i] = false;
      }
    }
  }
  f.close();
  std::cout << counter;
  return 0;
}
