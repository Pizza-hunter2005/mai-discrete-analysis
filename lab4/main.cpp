#include <iostream>
#include <vector>
#include <deque>
#include <unordered_map>
#include <string>
#include <cctype>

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
        if (i <= r) {
            z[i] = std::min(r - i + 1, z[i - l]);
        }
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
            ++z[i];
        }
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

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::deque<std::string> pattern;
    std::string word;
    char c;

    while ((c = getchar()) != EOF) {
        if (c != ' ' && c != '\n') {
            word += std::tolower(c);
        } else {
            if (!word.empty()) {
                pattern.push_back(word);
                word.clear();
            }
            if (c == '\n') break;
        }
    }

    std::deque<std::string> textWindow;
    std::deque<WordPosition> positionWindow;

    std::vector<int> sp = buildSP(pattern);
    int line_number = 1, word_number = 1;

    word.clear();
    while ((c = getchar()) != EOF) {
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
                    std::cout << positionWindow.front().line_number << ","
                              << positionWindow.front().word_number << "\n";
                }

                for (int i = 0; i < shift; ++i) {
                    textWindow.pop_front();
                    positionWindow.pop_front();
                }
            }
        }
    }

    return 0;
}
