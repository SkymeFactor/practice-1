#include <iostream>
#include <fstream>
#include <cstring>

const int kBufferSize = 100, kAlphabetSize = 26;

char* find_arg(int argc, char** argv, const char* arg) {
  int pos = -1;

  for (int i = 0; i < argc; i++) {
    if (strcmp(argv[i], arg) == 0) {
      pos = i + 1;
      break;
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
  if (!fs.is_open()) {
    std::cout << "Failed to open the file!\n";
    return 3;
  }
  fs >> std::noskipws;

  int answer = 0;
  long long needed_letters = 0, checked_letters = 0; //masks of the words
  char c;
  for (int i = 0; input_word[i] != '\0'; i++) {
    if (input_word[i] >= 'a' && input_word[i] <= 'z') needed_letters |= (long long)1 << (input_word[i] - 'a');
    else {
      std::cout << "Mistake in the word!\n";
      return 4;
    }
  }

  while (fs >> c) {
    if (c == ' ' || c == '\n') {
      if ((needed_letters & checked_letters) == needed_letters) answer++;
      checked_letters = 0;
      continue;
    }

    if (c >= 'a' && c <= 'z') checked_letters |= (long long)1 << (c - 'a');
    else {
      std::cout << "Mistake in the file!\n";
      return 4;
    }
  }
  if ((needed_letters & checked_letters) == needed_letters) answer++;
  checked_letters = 0;

  std::cout << answer << '\n';

  return 0;
}
