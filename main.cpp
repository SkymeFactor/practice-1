#include <cstring>
#include <fstream>
#include <iostream>

// сначала считываем argc, argv. потом пишем парсер, с помощью strcmp сравниваем --word и --file
// с тем чё мы принимаем. если это одна и та же штука(то есть strcmp вернёт 1) мы проверяем не
// является ли это последним словом в строке и если нет, то мы закидываем в аргуметы слово и путь к файлу

 
int main(int argc, char** argv) {
    char* word = nullptr;
    char* path_to_file = nullptr;
    for (int i = 1; i < argc; i++) {
        if (strcmp("--word", argv[i - 1]) == 0) {
            word = argv[i];
        }
        if (strcmp("--file", argv[i - 1]) == 0) {
            path_to_file = argv[i];
        }
    }
    if (!word || !path_to_file) {
        std::cout << "Error" << std::endl;
        return 1;
    }
    std::cout << path_to_file << " " << word << std::endl;

    // считать файл с помощью ifstream, если чёто не так вывести ошибку.  создать переменную по
    // которой ходить через файл.get(). создаём переменную count которая будет ответом
    // проходимся по word, закидываем буквы в массив размера 255 типа true если встречалась
    // дальше идём по файлу while-ом и крч чекаем ой нет короче наоборот всё мы новый массив каждый 
    // раз создаём и идём по word
    char letter;
    int count = 0;
    std::ifstream file(path_to_file);
    bool letter_check[255];
    if (!file) {
        std::cout << "Error!";
        return 1;
    }
    for (int i = 0; i < 255; i++) {
        letter_check[i] = false;
    }
    
    while (file.get(letter)) {
        if (letter != ' ' && letter != '\n') {
            letter_check[letter + 128] = true;
        }
        else {
            bool flag = true;
            for (int i = 0; i < std::strlen(word); i++) {
                if (!letter_check[word[i] + 128]) {
                    flag = false;
                }
            }
            if (flag) {
                count++;
            }
            for (int i = 0; i < 255; i++) {
                letter_check[i] = false;
            }
        }
    }
    bool flag = true;
    for (int i = 0; i < std::strlen(word); i++) {
        if (!letter_check[word[i] + 128]) {
            flag = false;
        }
    }
    if (flag) {
        count++;
    }
    file.close();
    std::cout << count;
    return 0;

}
