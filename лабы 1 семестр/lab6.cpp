#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <locale>
#include <string>
#include <vector>

std::time_t Now() {
    auto now = std::chrono::system_clock::now();
    return std::chrono::system_clock::to_time_t(now);
}

auto FormatTime(time_t time, bool is_utc_format) {
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable: 4996)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif

    return is_utc_format
        ? std::put_time(std::gmtime(&time), "%x %X")
        : std::put_time(std::localtime(&time), "%x %X");

#if defined(_MSC_VER)
#pragma warning(pop)
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
}

bool IsEmptyFile(std::ifstream& fin) {
    return fin.peek() == std::ifstream::traits_type::eof();
}

std::string getText(const std::string& ifname, std::ofstream& log) {
    log << FormatTime(Now(), false) << " | opening file \"" << ifname << "\"" << std::endl;
    std::ifstream fin{ ifname };
    if (!fin.is_open()) {
        log << FormatTime(Now(), false) << " | error: could no open file \"" << ifname << "\"" << std::endl;
        throw "Error: could no open file \"" + ifname + "\"";
    }
    log << FormatTime(Now(), false) << " | file \"" << ifname << "\" has been opened successfully" << std::endl;

    if (IsEmptyFile(fin)) {
        log << FormatTime(Now(), false) << " | error: file \"" << ifname << "\" is empty" << std::endl;
        throw "Error: file \"" + ifname + "\" is empty";
    }

    log << FormatTime(Now(), false) << " | reading from \"" << ifname << "\"" << std::endl;
    std::string text;
    char b;
    while (fin.get(b)) {
        text += b;
    }
    fin.close();
    log << FormatTime(Now(), false) << " | got text: \"" << text << "\"" << std::endl;
    return text;
}

std::string shiv(std::string text, std::ofstream& log) {
    log << FormatTime(Now(), false) << " | compressing text" << std::endl;
    std::string result;
    for (size_t i = 0; i < text.size(); i++) {
        int count = 1;
        while (i + 1 < text.size() && text[i] == text[i + 1]) {
            i++;
            count++;
        }
        result += text[i];
        if (count > 1) {
            result += std::to_string(count);
        }
    }
    log << FormatTime(Now(), false) << " | compressed text: \"" << result << "\"" << std::endl;
    return result;
}

void out(std::string result, const std::string& ofname, std::ofstream& log) {
    log << FormatTime(Now(), false) << " | opening file \"" << ofname << "\"" << std::endl;
    std::ofstream fout{ ofname };

    if (!fout.is_open()) {
        log << FormatTime(Now(), false) << " | error: could no open file \"" << ofname << "\"" << std::endl;
        throw "Error: could no open file \"" + ofname + "\"";
    }
    log << FormatTime(Now(), false) << " | file \"" << ofname << "\" has been opened successfully" << std::endl;

    log << FormatTime(Now(), false) << " | writing result to \"" << ofname << "\"" << std::endl;
    fout << result;
    fout.close();
}

int main() {
    std::cout.imbue(std::locale("ru_RU.UTF-8"));

    const std::string ifname = "input.txt";
    const std::string ofname = "output.txt";
    std::ofstream log{ "log.txt", std::ios::app };
    log.imbue(std::locale("ru_RU.UTF-8"));

    int code = 0;
    try {
        std::string text = getText(ifname, log);
        std::string result = shiv(text, log);
        out(result, ofname, log);
        std::cout << "success" << std::endl;
    }
    catch (const std::string& msg) {
        std::cout << msg << std::endl;
        code = 1;
    }

    log << FormatTime(Now(), false) << " | progam has ended with code " << code << std::endl;
    log.close();
    return code;
}
