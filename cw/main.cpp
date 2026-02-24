#include <iostream>
#include <vector>
#include <cmath>
#include <queue>
#include <tuple>
#include <iomanip>
#include <chrono>


using ll = long long;
using T = std::tuple<double, double, int>;


struct Edge {
    int v;
    double weight;
    Edge (int vert = 0, double w = 0) : v(vert), weight(w) {}
};


int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    auto start_time = std::chrono::high_resolution_clock::now();
    
    int n, m, q, a, b;
    std::cin >> n >> m;
    std::vector<ll> x(n + 1);
    std::vector<ll> y(n + 1);
    std::vector<std::vector<Edge>> paths(n + 1);
    for(int i = 1; i < n + 1; ++i) {
        std::cin >> x[i] >> y[i];
    }
    int u, v;
    double w;
    for(int i = 0; i < m; ++i) {
        std::cin >> u >> v;
        long double dx = (long double)x[u] - (long double)x[v];
        long double dy = (long double)y[u] - (long double)y[v];
        w = (double)std::sqrt(dx * dx + dy * dy);
        paths[u].emplace_back(Edge{v, w});
        paths[v].emplace_back(Edge{u, w});
    }
    std::cin >> q;
    //f(v) = g(v) + h(v)
    std::vector<long double> g(n + 1);
    
    double h0, res;
    for(int i = 0; i < q; ++i) {
        std::cin >> a >> b;
        if(a == b) {
            std::cout << 0.0 << '\n';
            continue;
        }

        for(int j = 0; j < n + 1; ++j) {
            g[j] = 1e15;
        }
        g[a] = 0.0;
        std::priority_queue <T, std::vector<T>, std::greater<T>> pq;
        long double dx = (long double)x[a] - (long double)x[b];
        long double dy = (long double)y[a] - (long double)y[b];
        h0 = (double)std::sqrt(dx * dx + dy * dy);
        pq.emplace(h0, 0.0, a);
        res = -1;
        while(!pq.empty()){
            auto [fcur, gcur, v] = pq.top();
            pq.pop();
            if (gcur > g[v] + 1e-9) {
                continue;
            }
            if (v == b) {
                res = g[v];
                break;
            }
            for(auto &edge : paths[v]) {
                int vert = edge.v;
                double w = edge.weight;
                double new_g = w + g[v];
                double new_h;
                if (new_g + 1e-9 < g[vert]) {
                    g[vert] = new_g;
                    long double dx = (long double)x[vert] - (long double)x[b];
                    long double dy = (long double)y[vert] - (long double)y[b];
                    new_h = (double)std::sqrt(dx * dx + dy * dy);
                    pq.emplace(new_g + new_h, new_g, vert);
                }
            }
        }
        if (res < -0.8) {
            std::cout << -1 << '\n';

        } else {
            std::cout << std::fixed << std::setprecision(10) << res << '\n';
        }
    }
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
    std::cerr << duration.count() << std::endl; 
    return 0;
}
