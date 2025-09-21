#include <iostream>
#include <fstream>

int main(int argc, char* argv[]) {
  
    char* mainWord = argv[2];
    char* path = argv[4];

    int length = 0;
    while (mainWord[length] != '\0') {
        length++;
    }

    std::ifstream file(path);

    char word[100]; 
    while (file >> word) {
        int count = 0;
        for(int i = 0; mainWord[i] != '\0'; i++) {
            for(int j = 0; word[j] != '\0'; j++) {
                if(mainWord[i] == word[j]) {
                    count += 1;
                    break;
                }
            }
        }

        if(count == length) {
            std::cout << word << " ";
        }

    }

    std::cout << std::endl;
    return 0;
}
