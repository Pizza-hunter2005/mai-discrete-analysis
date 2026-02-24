// simple_stress.cpp
// Компиляция: g++ -O2 -std=c++17 simple_stress.cpp -o simple_stress
#include <bits/stdc++.h>
using namespace std;

struct Piece { int l, r, ind; };

static unsigned long long g_inner_iters = 0; // счётчик итераций внутреннего while

vector<Piece> cover_interval(vector<Piece> pieces, int m) {
    int n = (int)pieces.size();
    sort(pieces.begin(), pieces.end(), [](const Piece &a, const Piece &b) {
        if (a.l != b.l) return a.l < b.l;
        return a.r > b.r;
    });
    int idx = 0, current_end = 0;
    vector<Piece> chosen;
    while (current_end < m) {
        int best_idx = -1;
        int best_r = current_end;
        while (idx < n && pieces[idx].l <= current_end) {
            ++g_inner_iters; // считаем проход по элементам в "кандидатной" части
            if (pieces[idx].r > best_r) {
                best_r = pieces[idx].r;
                best_idx = idx;
            }
            ++idx;
        }
        if (best_idx == -1) return {}; // невозможно покрыть
        chosen.push_back(pieces[best_idx]);
        current_end = best_r;
    }
    sort(chosen.begin(), chosen.end(), [](const Piece &a, const Piece &b) { return a.ind < b.ind; });
    return chosen;
}

// Генератор: все L = 0, R распределены равномерно [0, 2*M]
vector<Piece> gen_all_L_zero(int n, int M, std::mt19937 &rng) {
    vector<Piece> v; v.reserve(n);
    uniform_int_distribution<int> dR(0, 2*M);
    for (int i = 0; i < n; ++i) {
        int r = dR(rng);
        v.push_back({0, r, i});
    }
    return v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Настройка: количества элементов N и параметры теста
    vector<int> Ns = {10000, 30000, 80000, 200000, 500000, 1000000, 10000000, 100000000}; // можно изменять в зависимости от RAM/CPU
    int M = 100000;               // цель покрытия [0, M]
    int repeats = 5;              // сколько прогонов для каждого N (будем брать медиану)

    // Заголовок CSV
    cout << "N,time_ms,inner_iters,chosen_cnt\n";

    std::mt19937 rng(123456);

    for (int N : Ns) {
        // подготовка данных
        auto data = gen_all_L_zero(N, M, rng);

        // повторные прогоны, измеряем время
        vector<double> times;
        unsigned long long inner_at_first = 0;
        size_t chosen_count = 0;
        for (int r = 0; r < repeats; ++r) {
            // копия данных, т.к. cover_interval сортирует
            auto copy_data = data;
            g_inner_iters = 0;
            auto t0 = chrono::high_resolution_clock::now();
            auto res = cover_interval(move(copy_data), M);
            auto t1 = chrono::high_resolution_clock::now();
            double ms = chrono::duration<double, milli>(t1 - t0).count();
            times.push_back(ms);
            if (r == 0) {
                inner_at_first = g_inner_iters;
                chosen_count = res.size();
            }
            // небольшой прогрев между запусками (не обязателен)
        }
        sort(times.begin(), times.end());
        double med = times[times.size()/2];

        cout << N << "," << fixed << setprecision(6) << med << "," << inner_at_first << "," << chosen_count << "\n";
        cout.flush();
    }

    return 0;
}
