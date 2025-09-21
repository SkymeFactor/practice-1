#include <iostream>
#include <fstream>
#include <cstring>

const int kBufferSize = 100;

char* find_arg(int argc, char** argv, const char* arg) {
  int pos = -1;

  for (int i = 0; i < argc; i++) {
    if (strcmp(argv[i], arg) == 0) {
      if (pos == -1) {
        pos = i + 1;
      }
    }
  }

  if (pos == -1 || pos == argc)
    return nullptr;
  return argv[pos];
}

int main(int argc, char** argv) {
  char* input_word = find_arg(argc, argv, "--word");
  char* filename = find_arg(argc, argv, "--file");

  if (argc < 5) {
    std::cout << "Too few arguments!\n";
    return 1;
  }
  if (input_word == nullptr || filename == nullptr || strcmp(filename, "--word") == 0 
    || strcmp(input_word, "--file") == 0) {
    std::cout << "Wrong input format!\n";
    return 2;
  }
 
  std::fstream fs(filename);

  int answer = 0;
  char checked_word[kBufferSize];

  while (fs >> checked_word) {
    bool fits = true;
    bool letters['z' - 'a' + 1];

    for (int i = 0; checked_word[i] != '\0'; i++) {
      letters[checked_word[i] - 'a'] = true;
    }
    for (int i = 0; input_word[i] != '\0'; i++) {
      if (letters[input_word[i] - 'a'] == 0)
        fits = false;
    }

    if (fits) {
      answer++;
    }
  }

  std::cout << answer << '\n';

  return 0;
}
