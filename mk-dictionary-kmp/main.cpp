#include <iostream>
#include <string>
#include <string_view>
#include <vector>

#ifdef _WIN32
#include <cstdio>
#include <fcntl.h>
#include <io.h>
#include <windows.h>
#endif

bool readQuery(std::string& input) {
#ifdef _WIN32
    DWORD mode;
    if (GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &mode)) {
        if (_setmode(_fileno(stdin), _O_U16TEXT) == -1) return false;
        std::wstring query;
        if (!std::getline(std::wcin, query)) return false;
        if (query.empty()) return true;
        const int length = static_cast<int>(query.size());
        const int bytes = WideCharToMultiByte(CP_UTF8, 0, query.data(), length, nullptr, 0, nullptr, nullptr);
        if (bytes == 0) return false;
        input.resize(bytes);
        return WideCharToMultiByte(CP_UTF8, 0, query.data(), length, input.data(), bytes, nullptr, nullptr) != 0;
    }
#endif
    return static_cast<bool>(std::getline(std::cin, input));
}

std::string normalize(std::string_view text) {
    constexpr std::string_view lower = "абвгдѓежзѕијклљмнњопрстќуфхцчџш";
    constexpr std::string_view upper = "АБВГДЃЕЖЗЅИЈКЛЉМНЊОПРСТЌУФХЦЧЏШ";
    if (text.size() % 2 != 0) return {};
    std::string key;
    for (std::size_t i = 0; i < text.size(); i += 2) {
        auto position = lower.find(text.substr(i, 2));
        if (position == lower.npos) position = upper.find(text.substr(i, 2));
        if (position == lower.npos || position % 2 != 0) return {};
        key += static_cast<char>(1 + position / 2);
    }
    return key;
}

// lps[i] е должината на најдолгиот сопствен префикс што е и суфикс.
std::vector<std::size_t> computeLps(std::string_view pattern) {
    std::vector<std::size_t> lps(pattern.size());
    for (std::size_t i = 1, matched = 0; i < pattern.size(); ++i) {
        while (matched && pattern[i] != pattern[matched]) matched = lps[matched - 1];
        if (pattern[i] == pattern[matched]) ++matched;
        lps[i] = matched;
    }
    return lps;
}

bool kmp(std::string_view text, std::string_view pattern, const std::vector<std::size_t>& lps) {
    if (pattern.empty()) return true;
    std::size_t matched = 0;
    for (char letter : text) {
        while (matched && letter != pattern[matched]) matched = lps[matched - 1];
        if (letter == pattern[matched] && ++matched == pattern.size()) return true;
    }
    return false;
}

struct Word {
    std::string_view name, part, definition, base;
};

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    const Word words[] = {
        {"теле", "именка", "Младенче на крава.", ""},
        {"телевизор", "именка", "Уред за прикажување телевизиска програма.", ""},
        {"Телеграм", "сопствена именка", "Апликација за размена на пораки.", ""},
        {"телеграма", "именка", "Порака пренесена преку телеграф.", ""},
        {"телефон", "именка", "Уред за разговор на далечина.", ""},
        {"телефонира", "глагол", "Разговара по телефон.", ""},
        {"телефонски", "придавка", "Кој се однесува на телефон.", ""},
        {"телиња", "именка", "Множина од „теле“.", "теле"}
    };

    std::string input;
    std::cout << "Внеси најмалку 4 македонски букви: " << std::flush;
    if (!readQuery(input)) return 0;
    const auto pattern = normalize(input);
    if (pattern.size() < 4) {
        std::cout << "Потребни се најмалку 4 македонски букви.\n";
        return 0;
    }

    const auto lps = computeLps(pattern);
    bool found = false;
    for (const auto& word : words) {
        if (kmp(normalize(word.name), pattern, lps) || kmp(normalize(word.base), pattern, lps)) {
            std::cout << word.name << " (" << word.part << ") — " << word.definition << '\n';
            found = true;
        }
    }
    if (!found) std::cout << "Нема резултати.\n";
}
