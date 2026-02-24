#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    string s;
    int m;
    cin >> s >> m;
    int L = (int)s.size();
    vector<int> digits(L);
    for (int i = 0; i < L; ++i) digits[i] = s[i] - '0';
    
    ull answer = 0;

    for (int len = 1; len <= L; ++len) {
        if (len < L) {
            vector<ull> cur((size_t)m * 2, 0), nxt((size_t)m * 2, 0);
            cur[0 * 2 + 0] = 1;
            for (int pos = 0; pos < len; ++pos) {
                fill(nxt.begin(), nxt.end(), 0);
                int stringDigit = digits[pos];
                int minDigit = (pos == 0) ? 1 : 0;
                for (int rem = 0; rem < m; ++rem) {
                    size_t base = (size_t)rem * 2;
                    ull ways0 = cur[base + 0];
                    if (ways0) {
                        for (int d = minDigit; d <= stringDigit; ++d) {
                            int lex2 = (d < stringDigit) ? 1 : 0;
                            int rem2 = (int)((rem * 10LL + d) % m);
                            nxt[(size_t)rem2 * 2 + lex2] += ways0;
                        }
                    }
                    ull ways1 = cur[base + 1];
                    if (ways1) {
                        for (int d = minDigit; d <= 9; ++d) {
                            int rem2 = (int)((rem * 10LL + d) % m);
                            nxt[(size_t)rem2 * 2 + 1] += ways1;
                        }
                    }
                }
                cur.swap(nxt);
            }
            answer += cur[0 * 2 + 0];
            answer += cur[0 * 2 + 1];
        } else {
            vector<ull> cur((size_t)m * 4, 0), nxt((size_t)m * 4, 0);
            cur[0 * 4 + 0 * 2 + 1] = 1;
            for (int pos = 0; pos < L; ++pos) {
                fill(nxt.begin(), nxt.end(), 0);
                int stringDigit = digits[pos];
                int minDigit = (pos == 0) ? 1 : 0;
                for (int rem = 0; rem < m; ++rem) {
                    size_t base = (size_t)rem * 4;
                    ull ways = cur[base + 0 * 2 + 1];
                    if (ways) {
                        for (int d = minDigit; d <= stringDigit; ++d) {
                            int lex2 = (d < stringDigit) ? 1 : 0;
                            int tight2 = (d == stringDigit) ? 1 : 0;
                            int rem2 = (int)((rem * 10LL + d) % m);
                            nxt[(size_t)rem2 * 4 + lex2 * 2 + tight2] += ways;
                        }
                    }
                    ways = cur[base + 1 * 2 + 1];
                    if (ways) {
                        for (int d = minDigit; d <= stringDigit; ++d) {
                            int lex2 = 1;
                            int tight2 = (d == stringDigit) ? 1 : 0;
                            int rem2 = (int)((rem * 10LL + d) % m);
                            nxt[(size_t)rem2 * 4 + lex2 * 2 + tight2] += ways;
                        }
                    }
                    ways = cur[base + 1 * 2 + 0];
                    if (ways) {
                        for (int d = minDigit; d <= 9; ++d) {
                            int rem2 = (int)((rem * 10LL + d) % m);
                            nxt[(size_t)rem2 * 4 + 1 * 2 + 0] += ways;
                        }
                    }
                }
                cur.swap(nxt);
            }
            answer += cur[0 * 4 + 1 * 2 + 0];
        }
    }

    cout << answer << "\n";
    return 0;
}
