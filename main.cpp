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

int main(int argc, char** argv) {
  correct arguments;

  arguments.path = "";
  arguments.word = "";

  GetArguments(&arguments, argc, argv);

  std::cout << arguments.path << " " << arguments.word << std::endl;

  return 0;
}
