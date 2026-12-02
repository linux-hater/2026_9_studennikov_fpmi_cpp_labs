#include <iostream>
#include <random>
#include <string>

int vvod(double arr[]) {
    int ke;
    std::cout << "vvedite kolichestvo elementov do 100\n";
    std::cin >> ke;
    if (ke <= 0 || ke > 100) {
        std::cout << "ot 1 do 100\n";
        return -1;
    }

    std::cout << "vvesti elementi? ili random y/n\n";
    std::string a;
    std::cin >> a;

    if (a == "y") {
        std::cout << "vvedite elementi\n";
        for (int i = 0; i < ke; ++i) {
            std::cin >> arr[i];
        }
    } else if (a == "n") {
        double lg = 0, rg = 0;
        std::cout << "vvedite razbros elemetov\not\n";
        std::cin >> lg;
        std::cout << "do\n";
        std::cin >> rg;

        std::mt19937 genmas(452);
        std::uniform_real_distribution<double> distmas(lg, rg);
        for (int i = 0; i < ke; ++i) {
            arr[i] = distmas(genmas);
        }
    } else {
        std::cout << "OSHIBKA\n";
        return -1;
    }

    std::cout << "Massiv:\n";
    for (int i = 0; i < ke; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";
    return ke;
}

void sdvig(double arr[], int from, int to) {
    if (from == to) return;
    double a = arr[from];
    if (from > to) {
        for (int i = from; i > to; --i) {
            arr[i] = arr[i - 1];
        }
    } else {
        for (int i = from; i < to; ++i) {
            arr[i] = arr[i + 1];
        }
    }
    arr[to] = a;
}

void grob(double arr[], int ke) {
    if (ke <= 0) return;

    int chetPos = 0;

    for (int i = 0; i < ke && chetPos < ke; ++i) {
        int cel = static_cast<int>(arr[i]);
        if (cel >= 0 && cel <= 10) {
            sdvig(arr, i, chetPos);
            chetPos += 2;
        }
    }

    if (chetPos == 0) {
        std::cout << "Net takich\n";
        return;
    }

    std::cout << "Preobrazovannyi massiv:\n";
    for (int i = 0; i < ke; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";
}

int main() {
    double arr[100];
    int ke = vvod(arr);
    if (ke != -1) {
        grob(arr, ke);
    }
    return 0;
}
