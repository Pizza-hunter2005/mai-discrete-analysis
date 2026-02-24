#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    if (argc < 4) {
        cerr << "Usage: gen_queries <graph> <num_queries> <output>\n";
        return 1;
    }

    string graph = argv[1];
    long long Q = atoll(argv[2]);
    string out = argv[3];

    ifstream in(graph, ios::binary);

    uint32_t N;
    in.read((char*)&N, sizeof(N));

    in.seekg(sizeof(float)*2*N, ios::cur); // skip nodes

    vector<uint32_t> ids(N);
    in.read((char*)ids.data(), sizeof(uint32_t)*N);

    mt19937_64 rng(123456);
    uniform_int_distribution<uint32_t> dist(0, N-1);

    ofstream fout(out);

    for (long long i = 0; i < Q; i++) {
        uint32_t a = ids[dist(rng)];
        uint32_t b = ids[dist(rng)];
        fout << a << " " << b << "\n";
    }

    cerr << "Generated " << Q << " queries\n";
}