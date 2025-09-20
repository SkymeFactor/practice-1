#include <iostream>
#include <fstream>
#include <cstring>

int main(int argc, char** argv) {
  if (!(argc == 5 && strcmp(argv[1], "--word") == 0 && strcmp(argv[3], "--file") == 0)) {
    std::cout << "Wrong input format";
    return 1;
  }

  char* input_word = argv[2];
  char* filename = argv[4];
 
  std::fstream fs;
  fs.open(filename);

  int answer = 0;
  char file_word[100];

  while (fs >> file_word) {
    bool fits = true;

    for (int i = 0; input_word[i] != '\0'; i++) {
      if (strchr(file_word, input_word[i]) == nullptr) {
        fits = false;
        break;
      }
    }

    if (fits) {
      answer++;
    }
  }

  std::cout << answer << '\n';
  fs.close();

  return 0;
}
