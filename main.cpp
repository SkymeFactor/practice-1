#include <iostream>
#include <fstream>
#include <cstring>

struct correct {

  char* path;
  char* word;

};

void GetArguments(correct* arguments, int ammount_of_args, char** argv) {

  for (int i = 0;i < ammount_of_args; i++) {

    if (strcmp(argv[i], "--word") == 0 && i != ammount_of_args - 1) {
      arguments->word = argv[i+1];
    }

    if (strcmp(argv[i], "--file") == 0 && i != ammount_of_args - 1) {
      arguments->path = argv[i+1];
    }

  }

}

int CountWordsWithSameLetters(char* path, char* word){

  int good_elemnts = 0;
  std::ifstream file;
  file.open(path);

  if (!file.is_open()) {
    std::cerr << "Invalid file path" << std::endl;
    return -1;
  }

  int word_letters_counter[52] = {0}; // for all letters a-z A-Z

  int word_index = 0;

  while (word[word_index] != '\0'){
    if (word[word_index] <= 'Z') {
      word_letters_counter[0 + word[word_index]-'A'] = 1;
    } else {
      word_letters_counter[0 + word[word_index] - 'a' + 26] = 1; 
    }
    word_index++;
  }

  char readed_word[33];

  while (file >> readed_word){

    int readed_word_letters_counter[52] = {0};
    int readed_word_index = 0;

    while (readed_word[readed_word_index] != '\0'){
      if (readed_word_letters_counter[readed_word_index] <= 'Z') {
        readed_word_letters_counter[0 + readed_word[readed_word_index]-'A'] = 1;
      } else {
        std::cout << "small letter\n";
        readed_word_letters_counter[0 + readed_word[readed_word_index] - 'a' + 26] = 1; 
      }
      readed_word_index++;
    }
    
    bool flag = true; // check if word letters is a subset of readed_word
    for (int i = 0;i<52;i++){
      if (readed_word_letters_counter[i] < word_letters_counter[i]) {
        flag = false;
        break;
      }
    }

    if (flag) {
      good_elemnts++;
    }
    
  }

  file.close();

  return good_elemnts;

}

int main(int argc, char** argv) {
  correct arguments;

  arguments.path = "";
  arguments.word = "";

  GetArguments(&arguments, argc, argv);

  if (strcmp(arguments.path, "") == 0 || strcmp(arguments.word, "") == 0) {
    std::cerr << "Invalid input" << std::endl;
    return 1;
  }

  //std::cout << arguments.path << " " << arguments.word << std::endl;

  
  int counter = 0;
  counter = CountWordsWithSameLetters(arguments.path, arguments.word);
  if (counter == -1) {
    std::cerr << "Invalid file path\n";
    return 2;
  }

  std::cout << counter;

  return 0;
}
