#include<iostream>
#include<fstream>
#include<cstring>
enum Numbers{
    len_of_the_word=32
};
int main(int argc, char** argv){
    
    int index_word = -1;
    int index_path = -1;
    int counter =0;
    bool check1 = true;
    bool check2 = true;
    for (int i = 1;i<argc;i++){
        if (strcmp(argv[i], "--word") ==0 && i+1+1<=argc){
            index_word = i+1;
        }
        else if (strcmp(argv[i], "--file")==0 && i+1+1<=argc){
            index_path = i+1;
        }
    }
    if (index_path== -1 || index_word==-1){
        std::cout<<"errorgg";
    }
    else{
        std::ifstream file(argv[index_path]);
        char token[Numbers::len_of_the_word];
        while (file>>token){
                check1 = true;
                for (int j = 0;j<sizeof(argv[index_word]) and argv[index_word][j] != '\0';j++){
                    check2 = false;
                    for (int k = 0;k<sizeof(token) and token[k]!='\0';k++){
                        if (token[k] == argv[index_word][j]){
                            check2 = true;
                            break;
                        }
                    }
                    if (check2 == false){
                        check1 = false;
                        break;
                    }
                }
                if (check1){
                    counter+=1;
                }
            }
        } 
        std::cout<<counter;


}


