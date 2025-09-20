#include <cstring>
#include <fstream>
#include <iostream>

// struct that contains path and word entered by user
struct Correct {
  char* path = nullptr;
  char* word = nullptr;
};

// parse arguments
void GetArguments(Correct* arguments, int amount_of_args, char** argv) {
  for (int i = 1; i < amount_of_args; ++i) {
    if (strcmp(argv[i-1], "--word") == 0) {
      arguments->word = argv[i];
    }

    if (strcmp(argv[i-1], "--file") == 0) {
      arguments->path = argv[i];
    }
  }
}

// implement letter presence bitmap function
// Function fills a 52-element array mapping each letter
// to TRUE if present in word, FALSE otherwise
void FillWordsLetters(bool* word_letters_counter, char* word) {

  int word_index = 0;
  while (word[word_index] != '\0') {
    if ('A' <= word[word_index] && word[word_index] <= 'Z') {
      word_letters_counter[0 + word[word_index] - 'A'] = true;
    } else if ('a' <= word[word_index] && word[word_index] <= 'z') {
      word_letters_counter[0 + word[word_index] - 'a' + 26] = true;
    }
    word_index++;
  }

}

// count words, that has same letters as a word entered by user
int CountWordsWithSameLetters(char* path, char* word) {
  int good_elements = 0; // our answer
  std::ifstream file;
  file.open(path);

  if (!file.is_open()) {
    std::cerr << "Invalid file path" << std::endl;
    return -1;
  }

  bool word_letters_counter[52] = {false};  // For all letters a-z A-Z

  FillWordsLetters(word_letters_counter, word);

  char new_word[33] = {};

  while (file >> new_word) {
    bool new_word_letters_counter[52] = {false};

    FillWordsLetters(new_word_letters_counter, new_word);

    // Check if word letters is a subset of read_word
    bool is_subset = true;
    for (int i = 0; i < 52; i++) {
      if (!new_word_letters_counter[i] && word_letters_counter[i]) {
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

  GetArguments(&arguments, argc, argv);

  if (arguments.path == nullptr || arguments.word == nullptr) {
    std::cerr << "Invalid input" << std::endl;
    return 1;
  }

  int counter = CountWordsWithSameLetters(arguments.path, arguments.word);
  if (counter == -1) {
    return 2;
  }

  std::cout << counter;
  return 0;
}