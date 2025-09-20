#include <cstring>
#include <fstream>
#include <iostream>

struct Correct {
  char* path;
  char* word;
};

void GetArguments(Correct* arguments, int amount_of_args, char** argv) {
  for (int i = 0; i < amount_of_args; i++) {
    if (strcmp(argv[i], "--word") == 0 && i != amount_of_args - 1) {
      arguments->word = argv[i + 1];
    }

    if (strcmp(argv[i], "--file") == 0 && i != amount_of_args - 1) {
      arguments->path = argv[i + 1];
    }
  }
}

int CountWordsWithSameLetters(char* path, char* word) {
  int good_elements = 0;
  std::ifstream file;
  file.open(path);

  if (!file.is_open()) {
    std::cerr << "Invalid file path" << std::endl;
    return -1;
  }

  int word_letters_counter[52] = {0};  // For all letters a-z A-Z

  int word_index = 0;
  while (word[word_index] != '\0') {
    if (word[word_index] <= 'Z') {
      word_letters_counter[0 + word[word_index] - 'A'] = 1;
    } else {
      word_letters_counter[0 + word[word_index] - 'a' + 26] = 1;
    }
    word_index++;
  }

  char read_word[33];

  while (file >> read_word) {
    int read_word_letters_counter[52] = {0};
    int read_word_index = 0;

    while (read_word[read_word_index] != '\0') {
      if (read_word[read_word_index] <= 'Z') {
        read_word_letters_counter[0 + read_word[read_word_index] - 'A'] = 1;
      } else {
        read_word_letters_counter[0 + read_word[read_word_index] - 'a' + 26] = 1;
      }
      read_word_index++;
    }

    // Check if word letters is a subset of read_word
    bool is_subset = true;
    for (int i = 0; i < 52; i++) {
      if (read_word_letters_counter[i] < word_letters_counter[i]) {
        is_subset = false;
        break;
      }
    }

    if (is_subset) {
      good_elements++;
    }
  }

  file.close();
  return good_elements;
}

int main(int argc, char** argv) {
  Correct arguments;
  arguments.path = "";
  arguments.word = "";

  GetArguments(&arguments, argc, argv);

  if (strcmp(arguments.path, "") == 0 || strcmp(arguments.word, "") == 0) {
    std::cerr << "Invalid input" << std::endl;
    return 1;
  }

  int counter = CountWordsWithSameLetters(arguments.path, arguments.word);
  if (counter == -1) {
    std::cerr << "Invalid file path\n";
    return 2;
  }

  std::cout << counter;
  return 0;
}