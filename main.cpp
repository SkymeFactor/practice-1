#include <cstring>
#include <fstream>
#include <iostream>

const int kMaxWordLength = 33;
const int kMappingArraySize = 52;

// Struct that contains possible arguments entered by user.
struct Arguments {
  char* path = nullptr;
  char* word = nullptr;
};

// Parses command line arguments.
void GetArguments(Arguments* arguments, int amount_of_args, char** argv) {
  for (int i = 1; i < amount_of_args; ++i) {
    if (strcmp(argv[i-1], "--word") == 0) {
      arguments->word = argv[i];
    }
    if (strcmp(argv[i-1], "--file") == 0) {
      arguments->path = argv[i];
    }
  }
}

// Fills an array mapping each letter to true if present in word, false otherwise.
void FillWordsLetters(bool* word_letters_counter, const char* word) {
  int word_index = 0;
  while (word[word_index] != '\0') {
    if ('A' <= word[word_index] && word[word_index] <= 'Z') {
      word_letters_counter[word[word_index] - 'A'] = true;
    } else if ('a' <= word[word_index] && word[word_index] <= 'z') {
      word_letters_counter[word[word_index] - 'a' + 26] = true;
    }
    word_index++;
  }
}

// Counts words in file that have the same letters as the user input word.
int CountWordsWithSameLetters(const char* path, const char* word) {
  int good_elements = 0;

  std::ifstream file;
  file.open(path);

  if (!file.is_open()) {
    std::cerr << "Invalid file path" << std::endl;
    return -1;
  }

  bool word_letters_counter[kMappingArraySize] = {};  // For all letters a-z A-Z.
  
  FillWordsLetters(word_letters_counter, word);

  char new_word[kMaxWordLength] = {};

  while (file.getline(new_word, kMaxWordLength, ' ')) {
    bool new_word_letters_counter[kMappingArraySize] = {};
    FillWordsLetters(new_word_letters_counter, new_word);

    // Check if word letters is a subset of read_word
    bool is_subset = true;
    for (int i = 0; i < kMappingArraySize; ++i) {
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
  Arguments arguments;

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