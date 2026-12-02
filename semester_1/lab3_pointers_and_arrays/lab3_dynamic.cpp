#include <iostream>
#include <random>
#include <string>

int* vvod(int& ke) {
    std::cout << "vvedite kolichestvo elementov" << std::endl;
    std::cin >> ke;
    if (ke <= 0) {
        std::cout << "dolzhno byt bolshe 0" << std::endl;
        return nullptr;
    }

    int* arr = new int[ke];
    std::cout << "vvesti elementi? ili random y/n" << std::endl;
    std::string a;
    std::cin >> a;

    if (a == "y") {
        std::cout << "vvedite elementi" << std::endl;
        for (int i = 0; i < ke; ++i) {
            std::cin >> arr[i];
        }
    } else if (a == "n") {
        int lg = 0, rg = 0;
        std::cout << "vvedite razbros elemetov" << std::endl << "ot" << std::endl;
        std::cin >> lg;
        std::cout << "do" << std::endl;
        std::cin >> rg;

        std::mt19937 genmas(452);
        std::uniform_int_distribution<int> distmas(lg, rg);
        for (int i = 0; i < ke; ++i) {
            arr[i] = distmas(genmas);
        }
    } else {
        std::cout << "OSHIBKA" << std::endl;
        delete[] arr;
        return nullptr;
    }

    std::cout << "Massiv:" << std::endl;
    for (int i = 0; i < ke; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
    return arr;
}

void sdvig(int arr[], int from, int to) {
    if (from <= to) return;

    int a = arr[from];
    for (int i = from; i > to; --i) {
        arr[i] = arr[i - 1];
    }
    arr[to] = a;
}

void grob(int arr[], int ke) {
    if (ke <= 0) return;

    int kuda = 0;

    for (int i = 0; i < ke; ++i) {
        if (arr[i] < 0) {
            sdvig(arr, i, kuda);
            kuda++;
        }
    }

    if (kuda == 0) {
        std::cout << "Net -" << std::endl;
        return;
    }

    std::cout << "Preobrazovannyi massiv:" << std::endl;
    for (int i = 0; i < ke; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
}

int main() {
    int ke = 0;
    int* arr = vvod(ke);
    if (arr != nullptr) {
        grob(arr, ke);
        delete[] arr;
    }
    return 0;
}
