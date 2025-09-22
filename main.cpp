#include <cstring>
#include <iostream>
#include <fstream>

int main(int argc, char* argv[]) {
	if (argc < 5) {
		std::cout << "Not enough arguments" << std::endl;
		return 0;
	}
	char* keyword;
	char* file_path;
	bool kw_found = false;
	bool fp_found = false;
	for (int i = 0; i < argc - 1; ++i) {
		if (strcmp(argv[i], "--word") == 0) {
			keyword = argv[i + 1];
			kw_found = true;
			++i;
		} else if (strcmp(argv[i], "--file") == 0) {
			file_path = argv[i + 1];
			fp_found = true;
			++i;
		}
	}

	if (!kw_found) {
		std::cout << "word not specified" << std::endl;
		return 0;
	}
	if (!fp_found) {
		std::cout << "file path not specified" << std::endl;
		return 0;
	}

	int cnt = 0;
	std::ifstream f(file_path);
	char buffer[256];
	while (f >> buffer) {
		bool matches_keyword = true;
		for (int i = 0; keyword[i] != '\0'; ++i) {
			bool found = false;
			for (int j = 0; buffer[j] != '\0'; ++j) {
				if (buffer[j] == keyword[i]) {
					found = true;
					break;
				}
			}
			if (!found) {
				matches_keyword = false;
				break;
			}
		}
		if (matches_keyword) {
			++cnt;
		}
	}
	std::cout << cnt << std::endl;

	return 0;
}
