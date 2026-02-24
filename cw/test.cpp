#include <iostream>
#include <fstream>
#include <random>
#include <set>
#include <algorithm>

void generate_test_data(const std::string& filename, int n, int m, int q) {
    std::ofstream out(filename);
    std::mt19937 rng(42); // фиксированный seed для воспроизводимости
    std::uniform_int_distribution<long long> coord_dist(-100000000, 100000000);
    std::uniform_int_distribution<int> vertex_dist(1, n);
    
    out << n << " " << m << "\n";
    
    for(int i = 1; i <= n; ++i) {
        out << coord_dist(rng) << " " << coord_dist(rng) << "\n";
    }
    
    std::set<std::pair<int,int>> edges;
    while(edges.size() < (size_t)m) {
        int u = vertex_dist(rng);
        int v = vertex_dist(rng);
        if(u != v) {
            if(u > v) std::swap(u, v);
            edges.insert({u, v});
        }
    }
    
    for(auto [u, v] : edges) {
        out << u << " " << v << "\n";
    }
    
    out << q << "\n";
    for(int i = 0; i < q; ++i) {
        int a = vertex_dist(rng);
        int b = vertex_dist(rng);
        out << a << " " << b << "\n";
    }
    
    out.close();
    std::cout << "Generated " << filename << ": n=" << n << ", m=" << m << ", q=" << q << "\n";
}

int main() {

    generate_test_data("test1.txt", 1000, 1000, 10);
    generate_test_data("test2.txt", 16000, 16000, 100);
    generate_test_data("test3.txt", 16000, 16000, 1000);
    generate_test_data("test4.txt", 45000, 45000, 1000);
    generate_test_data("test5.txt", 90000, 90000, 1000);
    
    std::cout << "All tests generated successfully!\n";
    return 0;
}
