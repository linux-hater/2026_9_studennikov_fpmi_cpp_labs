#include <iostream>
#include <random>
#include <string>

int vvod(double arr[]) {
    int ke;
    std::cout << "vvedite kolichestvo elementov do 100" << std::endl;
    std::cin >> ke;
    if (ke <= 0 || ke > 100) {
        std::cout << "ot 1 do 100" << std::endl;
        return -1;
    }

    std::cout << "vvesti elementi? ili random y/n" << std::endl;
    std::string a;
    std::cin >> a;

    if (a == "y") {
        std::cout << "vvedite elementi" << std::endl;
        for (int i = 0; i < ke; ++i) {
            std::cin >> arr[i];
        }
    } else if (a == "n") {
        double lg = 0, rg = 0;
        std::cout << "vvedite razbros elemetov" << std::endl << "ot" << std::endl;
        std::cin >> lg;
        std::cout << "do" << std::endl;
        std::cin >> rg;

        std::mt19937 genmas(452);
        std::uniform_real_distribution<double> distmas(lg, rg);
        for (int i = 0; i < ke; ++i) {
            arr[i] = distmas(genmas);
        }
    } else {
        std::cout << "OSHIBKA" << std::endl;
        return -1;
    }

    std::cout << "Massiv:" << std::endl;
    for (int i = 0; i < ke; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
    return ke;
}

void sdvig(double arr[], int from, int to) {
    if (from <= to) return;

    double a = arr[from];
    for (int i = from; i > to; --i) {
        arr[i] = arr[i - 1];
    }
    arr[to] = a;
}

void grob(double arr[], int ke) {
    if (ke <= 0) return;

    int kuda = 0;

    for (int i = 0; i < ke && kuda < ke; ++i) {
        int cel = static_cast<int>(arr[i]);
        if (cel >= 0 && cel <= 10) {
            sdvig(arr, i, kuda);
            kuda += 2;
        }
    }

    if (kuda == 0) {
        std::cout << "Net takich" << std::endl;
        return;
    }

    std::cout << "Preobrazovannyi massiv:" << std::endl;
    for (int i = 0; i < ke; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
}

int main() {
    double arr[100];
    int ke = vvod(arr);
    if (ke != -1) {
        grob(arr, ke);
    }
    return 0;
}
