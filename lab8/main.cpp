#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (ll)9e18;

struct Edge {
    int u, v;
    int weight;
};


pair<double, ll> bellman_ford_time(int n, const vector<Edge>& edges, int start, int finish) {
    vector<ll> dist(n + 1, INF);
    dist[start] = 0;

    auto t0 = chrono::high_resolution_clock::now();

    for (int i = 0; i < n - 1; ++i) {
        bool changed = false;
        for (const auto &edge : edges) {
            if (dist[edge.u] != INF && dist[edge.v] > dist[edge.u] + edge.weight) {
                dist[edge.v] = dist[edge.u] + edge.weight;
                changed = true;
            }
        }
        if (!changed) break;
    }

    auto t1 = chrono::high_resolution_clock::now();
    double ms = chrono::duration<double, milli>(t1 - t0).count();

    ll ans = (dist[finish] == INF) ? LLONG_MAX : dist[finish];
    return {ms, ans};
}


void generate_graph_no_neg_cycles(int n, int m, vector<Edge>& out_edges, mt19937_64 &rng) {
    out_edges.clear();
    if (m < n - 1) m = n - 1; 


    const int PHI_MIN = -1000000;
    const int PHI_MAX = 1000000;
    const int DELTA_MAX = 10; 

    uniform_int_distribution<int> phi_dist(PHI_MIN, PHI_MAX);
    uniform_int_distribution<int> delta_dist(0, DELTA_MAX);


    vector<int> phi(n + 1);
    for (int i = 1; i <= n; ++i) phi[i] = phi_dist(rng);


    unordered_set<unsigned long long> used;
    used.reserve(m + 16);

    auto key = [](int a, int b)->unsigned long long {
        if (a > b) swap(a,b);
        return ( (unsigned long long)a << 32 ) | (unsigned int)b;
    };

 
    for (int v = 2; v <= n; ++v) {
        uniform_int_distribution<int> prev_dist(1, v-1);
        int u = prev_dist(rng);
        unsigned long long k = key(u,v);
        used.insert(k);

        int d1 = delta_dist(rng);
        int wuv = phi[v] - phi[u] + d1;
        out_edges.push_back({u, v, wuv});
    }

   
    uniform_int_distribution<int> vert_dist(1, n);
    while ((int)used.size() < m) {
        int a = vert_dist(rng);
        int b = vert_dist(rng);
        if (a == b) continue;
        unsigned long long k = key(a,b);
        if (used.find(k) != used.end()) continue;
        used.insert(k);
        int d1 = delta_dist(rng);
        int wab = phi[b] - phi[a] + d1;
        out_edges.push_back({a, b, wab});
    }
}


void run_benchmarks() {

    vector<pair<int,int>> tests = {
        {5000, 10000},
        {50000, 100000}, 
        {100000, 100000}, 
        {500000, 500000},
        {1000000, 1000000} 
    };

    mt19937_64 rng(chrono::high_resolution_clock::now().time_since_epoch().count());

    cout << setw(12) << "n" << setw(12) << "m" << setw(12) << "run1(ms)"
         << setw(12) << "run2(ms)" << setw(12) << "run3(ms)" << setw(14) << "avg(ms)" << "\n";
    cout << string(74, '-') << "\n";

    for (auto [n, m] : tests) {
       
        long long max_edges = 1LL * n * (n - 1) / 2;
        if (m > max_edges) m = (int)max_edges;

        vector<Edge> edges;
        generate_graph_no_neg_cycles(n, m, edges, rng);
        uniform_int_distribution<int> vert_dist(1, n);
        int start = vert_dist(rng);
        int finish = vert_dist(rng);
        
        array<double,3> times;
        ll last_ans = LLONG_MAX;
        for (int run = 0; run < 3; ++run) {
            
            shuffle(edges.begin(), edges.end(), rng);

            auto res = bellman_ford_time(n, edges, start, finish);
            times[run] = res.first;
            if (res.second != LLONG_MAX) last_ans = res.second;
        }
        double avg = (times[0] + times[1] + times[2]) / 3.0;
        cout << setw(12) << n << setw(12) << m
             << setw(12) << fixed << setprecision(2) << times[0]
             << setw(12) << times[1] << setw(12) << times[2]
             << setw(14) << avg << "\n";
    }


}

int main(int argc, char* argv[]) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (argc >= 2 && string(argv[1]) == "--bench") {
        run_benchmarks();
        return 0;
    }

   
    int n, m, start, finish;
    if (!(cin >> n >> m >> start >> finish)) return 0;

    vector<Edge> edges;
    edges.reserve(m * 2);
    vector<ll> dist(n + 1, INF);
    dist[start] = 0;

    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
       
        edges.push_back({u, v, w});
    }

    for (int i = 0; i < n - 1; ++i) {
        bool changed = false;
        for (const auto &edge : edges) {
            if (dist[edge.u] != INF && dist[edge.v] > dist[edge.u] + edge.weight) {
                dist[edge.v] = dist[edge.u] + edge.weight;
                changed = true;
            }
        }
        if (!changed) break;
    }

    if (dist[finish] == INF) {
        cout << "No solution\n";
    } else {
        cout << dist[finish] << "\n";
    }

    return 0;
}


