#include <iostream>
#include <vector>
#include <deque>
#include <string>
#include <cctype>
#include <random>
#include <chrono>
#include <sstream>

struct WordPosition {
    int line_number;
    int word_number;
};

// Z-функция
std::vector<int> zfunc(const std::deque<std::string>& s) {
    int n = s.size();
    std::vector<int> z(n, 0);
    int l = 0, r = 0;

    for (int i = 1; i < n; ++i) {
        // внутри блока переиспользуем уже вычисленные значения
        if (i <= r) {
            z[i] = std::min(r - i + 1, z[i - l]);
        }
        // вне блока считаем с нуля
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
            ++z[i];
        }
        // расширение блока 
        if (i + z[i] - 1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
    }
    return z;
}

// SP-функция на основе Z-функции
std::vector<int> buildSP(const std::deque<std::string>& pattern) {
    int n = pattern.size();
    std::vector<int> z = zfunc(pattern);
    std::vector<int> sp(n, 0);
    for (int i = n - 1; i > 0; --i) {
        int j = i + z[i] - 1;
        if (j < n) {
            sp[j] = z[i];
        }
    }
    return sp;
}

int cmp(const std::deque<std::string>& text, const std::deque<std::string>& pattern) {
    int match = 0;
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] == pattern[match])
            ++match;
        else
            return match;
    }
    return match;
}

// Генерация тестовых данных
std::string generateTestData(int num_lines, int words_per_line) {
    std::mt19937_64 rng(42);
    std::uniform_int_distribution<int> word_len_dist(3, 10);
    std::uniform_int_distribution<char> char_dist('a', 'z');
    
    std::ostringstream oss;
    for (int i = 0; i < num_lines; ++i) {
        for (int j = 0; j < words_per_line; ++j) {
            int word_len = word_len_dist(rng);
            for (int k = 0; k < word_len; ++k) {
                oss << char_dist(rng);
            }
            oss << " ";
        }
        oss << "\n";
    }
    return oss.str();
}

// Генерация шаблона для поиска
std::string generatePattern(int pattern_length) {
    std::mt19937_64 rng(42);
    std::uniform_int_distribution<int> word_len_dist(3, 6);
    std::uniform_int_distribution<char> char_dist('a', 'z');
    
    std::ostringstream oss;
    for (int i = 0; i < pattern_length; ++i) {
        int word_len = word_len_dist(rng);
        for (int j = 0; j < word_len; ++j) {
            oss << char_dist(rng);
        }
        oss << " ";
    }
    return oss.str();
}

void runSearchTest(const std::string& test_name, int num_lines, int words_per_line, int pattern_length) {
    std::cout << "Running test: " << test_name << " (" 
              << num_lines << " lines, " 
              << words_per_line << " words/line, pattern: " 
              << pattern_length << " words)... ";

    // Генерация тестовых данных
    std::string test_data = generateTestData(num_lines, words_per_line);
    std::string pattern_line = generatePattern(pattern_length);

    // Подготовка к тестированию
    auto start = std::chrono::high_resolution_clock::now();

    // Парсинг шаблона
    std::deque<std::string> pattern;
    std::istringstream pss(pattern_line);
    std::string word;
    while (pss >> word) {
        pattern.push_back(word);
    }

    // Инициализация структур для поиска
    std::vector<int> sp = buildSP(pattern);
    std::deque<std::string> textWindow;
    std::deque<WordPosition> positionWindow;
    int line_number = 1, word_number = 1;
    int match_count = 0;

    // Обработка тестовых данных
    std::istringstream iss(test_data);
    char c;
    word.clear();
    while (iss.get(c)) {
        if (c != ' ' && c != '\n') {
            word += std::tolower(c);
        } else {
            if (!word.empty()) {
                textWindow.push_back(word);
                positionWindow.push_back({line_number, word_number});
                ++word_number;
                word.clear();
            }

            if (c == '\n') {
                ++line_number;
                word_number = 1;
            }

            if (textWindow.size() == pattern.size()) {
                int match_len = cmp(textWindow, pattern);
                int shift = std::max(match_len - sp[std::max(match_len - 1, 0)], 1);

                if (match_len == pattern.size()) {
                    match_count++;
                }

                for (int i = 0; i < shift; ++i) {
                    textWindow.pop_front();
                    positionWindow.pop_front();
                }
            }
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << duration.count() << " ms, matches: " << match_count << "\n";
}

int main() {
    // Тесты производительности
    runSearchTest("Tiny test", 10, 5, 2);
    runSearchTest("Small test", 100, 10, 3);
    runSearchTest("Medium test", 1000, 15, 4);
    runSearchTest("Large test", 10000, 20, 5);
    runSearchTest("Huge test", 100000, 25, 6);

    return 0;
}