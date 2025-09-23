#include <iostream>
#include <cstring>
#include <fstream>

int main(int argc, char **argv)
{
	if (argc < 5)
	{
		// проверяем колличество аргументов
		std::cerr << "Count arguments must be four" << std::endl;
		return 0;
	}
	char *word = nullptr;
	char *file = nullptr;

	if (!std::strcmp(argv[2], "--word") ||
		!std::strcmp(argv[4], "--word") ||
		!std::strcmp(argv[2], "--file") ||
		!std::strcmp(argv[4], "--file"))
	{ // проверяем порядок элементов
		std::cerr << "Wrong order of arguments" << std::endl;
		return 0;
	}

	for (int i = 1; i < argc; i++)
	{ // получаем слово и файл
		if (!std::strcmp(argv[i], "--word"))
		{
			word = argv[i + 1];
		}
		if (!std::strcmp(argv[i], "--file"))
		{
			file = argv[i + 1];
		}
	}

	std::ifstream file_stream(file);

	if (!file_stream.is_open())
	{ // проверяем можно ли прочитать файл
		std::cerr << "error read file";
		return 1;
	}

	int count = 0;
	char token[100]; // разумный максимум

	while (file_stream >> token)
	{
		for (int word_index = 0; word_index < std::strlen(word); word_index++)
		{						 // перебираем каждую букву из слова и смотрим есть она в токене
			bool has_letter = 0; // устанавливаем флаг, если в токене нет буквы, то дальше можно не проверять
			for (int token_index = 0; token_index < std::strlen(token); token_index++)
			{
				if (token[token_index] == word[word_index])
				{
					if (word_index == std::strlen(word) - 1)
						count++;

					has_letter = 1;
					break;
				}
			}

			if (!has_letter)
				break;
		}
	}

	std::cout << count;

	file_stream.close(); // закрываем чтение файла
	return 0;
}
