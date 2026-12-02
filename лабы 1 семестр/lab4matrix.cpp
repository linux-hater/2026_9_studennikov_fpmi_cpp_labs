#include <iostream>
#include <random>
#include <string>

int** sozdat_matrix(int& str, int& stolb) {
	std::cout << "skolko strok" << std::endl;
	std::cin >> str;
	std::cout << "skolko stolbcov" << std::endl;
	std::cin >> stolb;
	if (str <= 0 || stolb <= 0) {
		std::cout << "bolshe 0" << std::endl;
		return nullptr;
	}

	int** matrix = new int*[str];
	for (int i = 0; i < str; ++i) {
		matrix[i] = new int[stolb];
	}

	std::cout << "vvesti elementi? ili random y/n" << std::endl;
	std::string a;
	std::cin >> a;

	if (a == "y") {
		std::cout << "vvedite elementi" << std::endl;
		for (int i = 0; i < str; ++i) {
			for (int j = 0; j < stolb; ++j) {
				std::cin >> matrix[i][j];
			}
		}
	} else if (a == "n") {
		int lg = 0, rg = 0;
		std::cout << "vvedite razbros elemetov" << std::endl << "ot" << std::endl;
		std::cin >> lg;
		std::cout << "do" << std::endl;
		std::cin >> rg;

		std::mt19937 gen(452);
		std::uniform_int_distribution<int> dist(lg, rg);
		for (int i = 0; i < str; ++i) {
			for (int j = 0; j < stolb; ++j) {
				matrix[i][j] = dist(gen);
			}
		}
	} else {
		std::cout << "OSHIBKA" << std::endl;
		for (int i = 0; i < str; ++i) {
			delete[] matrix[i];
		}
		delete[] matrix;
		return nullptr;
	}

	return matrix;
}

int** next_matrix(int** matrix, int str, int stolb) {
	int** mutant_matrix = new int*[str];
	for (int i = 0; i < str; ++i) {
		mutant_matrix[i] = new int[stolb];
	}
	for (int i = 0; i < str; ++i) {
		for (int j = 0; j < stolb; ++j) {
			int stolb_sum = 0;
			int str_sum = 0;

			for (int k = 0; k < stolb; ++k) {
				str_sum += matrix[i][k];
			}
			for (int p = 0; p < str; ++p) {
				stolb_sum += matrix[p][j];
			}
			mutant_matrix[i][j] = str_sum + stolb_sum - matrix[i][j];
		}
	}

	return mutant_matrix;
}

void pokaz_matrix(int** matrix, int str, int stolb) {
	for (int i = 0; i < str; ++i) {
		for (int j = 0; j < stolb; ++j) {
			std::cout << matrix[i][j] << "\t";
		}
		std::cout << std::endl;
	}
