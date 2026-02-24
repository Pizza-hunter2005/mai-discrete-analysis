#include <bits/stdc++.h>
using namespace std;

using u32 = uint32_t;
using u64 = uint64_t;
using i32 = int32_t;

static constexpr double INF_DIST = 1e18;
static constexpr double PI = 3.14159265358979323846;
static constexpr double EARTH_RADIUS = 6371000.0; 

static inline double deg2rad(double deg) { return deg * PI / 180.0; }

double haversine(double lat1, double lon1, double lat2, double lon2) {
    double phi1 = deg2rad(lat1);
    double phi2 = deg2rad(lat2);
    double dphi = deg2rad(lat2 - lat1);
    double dlambda = deg2rad(lon2 - lon1);
    double s = sin(dphi / 2.0);
    double t = sin(dlambda / 2.0);
    double a = s * s + cos(phi1) * cos(phi2) * t * t;
    double c = 2.0 * atan2(sqrt(a), sqrt(max(0.0, 1.0 - a)));
    return EARTH_RADIUS * c;
}

struct Args {
    string mode;
    string nodes_file;
    string edges_file;
    string graph_file;
    string input_file;
    string output_file;
    bool full_output = false;
};

Args parse_args(int argc, char** argv) {
    Args a;
    if (argc < 2) {
        throw runtime_error("Usage: prog preprocess|search [options]");
    }
    a.mode = argv[1];
    for (int i = 2; i < argc; ++i) {
        string key = argv[i];
        if (key == "--nodes" && i + 1 < argc) { a.nodes_file = argv[++i]; }
        else if (key == "--edges" && i + 1 < argc) { a.edges_file = argv[++i]; }
        else if (key == "--graph" && i + 1 < argc) { a.graph_file = argv[++i]; }
        else if (key == "--input" && i + 1 < argc) { a.input_file = argv[++i]; }
        else if (key == "--output" && i + 1 < argc) { 
            if (a.mode == "preprocess") {
                a.graph_file = argv[++i];
            } else {
                a.output_file = argv[++i];
            }
        }
        else if (key == "--full-output") { a.full_output = true; }
    }
    return a;
}

u32 find_index(const vector<u32>& sorted_ids, u32 id) {
    auto it = lower_bound(sorted_ids.begin(), sorted_ids.end(), id);
    if (it != sorted_ids.end() && *it == id) {
        return (u32)(it - sorted_ids.begin());
    }
    return UINT32_MAX;
}

void do_preprocess(const string& nodes_file, const string& edges_file, const string& out_graph) {
    cerr << "[preprocess] Starting...\n";
    cerr << "[preprocess] Pass 1: Reading edges to collect node IDs...\n";
    
    vector<u32> node_ids;
    node_ids.reserve(148'000'000);
    
    u64 edge_count = 0;
    
    {
        ifstream fe(edges_file);
        if (!fe) throw runtime_error("Cannot open edges file: " + edges_file);
        
        string line;
        while (getline(fe, line)) {
            if (line.empty()) continue;
            const char* ptr = line.c_str();
            char* end;
            long k = strtol(ptr, &end, 10);
            if (k <= 0) continue;
            ptr = end;
            u32 prev_id = 0;
            bool has_prev = false;
            
            for (long i = 0; i < k; ++i) {
                u32 id = (u32)strtoul(ptr, &end, 10);
                ptr = end;
                node_ids.push_back(id);
                
                if (has_prev) {
                    edge_count++;
                }
                prev_id = id;
                has_prev = true;
            }
        }
    }
    
    cerr << "[preprocess] Collected " << node_ids.size() << " node references\n";
    cerr << "[preprocess] Total edges: " << edge_count << "\n";
    cerr << "[preprocess] Sorting and deduplicating node IDs...\n";
    sort(node_ids.begin(), node_ids.end());
    node_ids.erase(unique(node_ids.begin(), node_ids.end()), node_ids.end());
    node_ids.shrink_to_fit();
    
    u32 n = (u32)node_ids.size();
    cerr << "[preprocess] Unique nodes: " << n << "\n";
    cerr << "[preprocess] Pass 1: Reading node coordinates...\n";
    vector<float> lat_arr(n, 0.0f);
    vector<float> lon_arr(n, 0.0f);
    vector<bool> found(n, false);
    
    {
        ifstream fn(nodes_file);
        if (!fn) throw runtime_error("Cannot open nodes file: " + nodes_file);
        
        string line;
        u64 lines_read = 0;
        u64 nodes_found = 0;
        
        while (getline(fn, line)) {
            if (line.empty()) continue;
            
            lines_read++;
            const char* ptr = line.c_str();
            char* end;
            u32 id = (u32)strtoul(ptr, &end, 10);
            ptr = end;
            u32 idx = find_index(node_ids, id);
            if (idx == UINT32_MAX) continue;
            float lat = strtof(ptr, &end);
            ptr = end;
            float lon = strtof(ptr, &end);
            lat_arr[idx] = lat;
            lon_arr[idx] = lon;
            found[idx] = true;
            nodes_found++;
        }
        
        cerr << "[preprocess] Found coordinates for " << nodes_found << " / " << n << " nodes\n";
    }
    
    u32 missing = 0;
    for (u32 i = 0; i < n; ++i) {
        if (!found[i]) missing++;
    }
    if (missing > 0) {
        cerr << "[preprocess] Warning: " << missing << " nodes have no coordinates!\n";
    }
    
    found.clear();
    found.shrink_to_fit();
    
    cerr << "[preprocess] Pass 2: Building adjacency list...\n";
    vector<u32> degree(n, 0);
    
    {
        ifstream fe(edges_file);
        string line;
        
        while (getline(fe, line)) {
            if (line.empty()) continue;
            
            const char* ptr = line.c_str();
            char* end;
            
            long k = strtol(ptr, &end, 10);
            if (k <= 0) continue;
            ptr = end;
            
            u32 prev_idx = UINT32_MAX;
            
            for (long i = 0; i < k; ++i) {
                u32 id = (u32)strtoul(ptr, &end, 10);
                ptr = end;
                
                u32 idx = find_index(node_ids, id);
                if (idx == UINT32_MAX) {
                    prev_idx = UINT32_MAX;
                    continue;
                }
                
                if (prev_idx != UINT32_MAX) {
                    degree[prev_idx]++;
                    degree[idx]++;
                }
                prev_idx = idx;
            }
        }
    }
    
    vector<u64> offset(n + 1, 0);
    for (u32 i = 0; i < n; ++i) {
        offset[i + 1] = offset[i] + degree[i];
    }
    
    u64 total_edges = offset[n];
    vector<u32> edge_to(total_edges);
    vector<float> edge_weight(total_edges);
    
    fill(degree.begin(), degree.end(), 0);
    
    {
        ifstream fe(edges_file);
        string line;
        
        while (getline(fe, line)) {
            if (line.empty()) continue;
            
            const char* ptr = line.c_str();
            char* end;
            
            long k = strtol(ptr, &end, 10);
            if (k <= 0) continue;
            ptr = end;
            
            u32 prev_idx = UINT32_MAX;
            
            for (long i = 0; i < k; ++i) {
                u32 id = (u32)strtoul(ptr, &end, 10);
                ptr = end;
                
                u32 idx = find_index(node_ids, id);
                if (idx == UINT32_MAX) {
                    prev_idx = UINT32_MAX;
                    continue;
                }
                
                if (prev_idx != UINT32_MAX) {
                    float w = (float)haversine(
                        lat_arr[prev_idx], lon_arr[prev_idx],
                        lat_arr[idx], lon_arr[idx]
                    );
                    u64 pos1 = offset[prev_idx] + degree[prev_idx];
                    edge_to[pos1] = idx;
                    edge_weight[pos1] = w;
                    degree[prev_idx]++;
                    
                    u64 pos2 = offset[idx] + degree[idx];
                    edge_to[pos2] = prev_idx;
                    edge_weight[pos2] = w;
                    degree[idx]++;
                }
                prev_idx = idx;
            }
        }
    }
    
    degree.clear();
    degree.shrink_to_fit();
    
    cerr << "[preprocess] Writing graph to " << out_graph << "...\n";
    
    ofstream fo(out_graph, ios::binary);
    if (!fo) throw runtime_error("Cannot create output file: " + out_graph);
    fo.write((const char*)&n, sizeof(n));
    u64 m = total_edges;
    fo.write((const char*)&m, sizeof(m));
    fo.write((const char*)node_ids.data(), n * sizeof(u32));
    fo.write((const char*)lat_arr.data(), n * sizeof(float));
    fo.write((const char*)lon_arr.data(), n * sizeof(float));
    fo.write((const char*)offset.data(), (n + 1) * sizeof(u64));
    fo.write((const char*)edge_to.data(), m * sizeof(u32));
    fo.write((const char*)edge_weight.data(), m * sizeof(float));
    fo.close();
    
    cerr << "[preprocess] Done! Graph size: " << n << " nodes, " << m << " edges\n";
}


struct Graph {
    u32 n;
    u64 m;
    vector<u32> node_ids;     
    vector<float> lat;
    vector<float> lon;
    vector<u64> offset;
    vector<u32> edge_to; 
    vector<float> edge_weight;
};

Graph load_graph(const string& graph_file) {
    cerr << "[search] Loading graph from " << graph_file << "...\n";
    
    ifstream fi(graph_file, ios::binary);
    if (!fi) throw runtime_error("Cannot open graph file: " + graph_file);
    
    Graph G;
    
    fi.read((char*)&G.n, sizeof(G.n));
    fi.read((char*)&G.m, sizeof(G.m));
    
    G.node_ids.resize(G.n);
    G.lat.resize(G.n);
    G.lon.resize(G.n);
    G.offset.resize(G.n + 1);
    G.edge_to.resize(G.m);
    G.edge_weight.resize(G.m);
    
    fi.read((char*)G.node_ids.data(), G.n * sizeof(u32));
    fi.read((char*)G.lat.data(), G.n * sizeof(float));
    fi.read((char*)G.lon.data(), G.n * sizeof(float));
    fi.read((char*)G.offset.data(), (G.n + 1) * sizeof(u64));
    fi.read((char*)G.edge_to.data(), G.m * sizeof(u32));
    fi.read((char*)G.edge_weight.data(), G.m * sizeof(float));
    
    fi.close();
    
    cerr << "[search] Loaded: " << G.n << " nodes, " << G.m << " edges\n";
    
    return G;
}


u32 get_index(const Graph& G, u32 orig_id) {
    auto it = lower_bound(G.node_ids.begin(), G.node_ids.end(), orig_id);
    if (it != G.node_ids.end() && *it == orig_id) {
        return (u32)(it - G.node_ids.begin());
    }
    return UINT32_MAX;
}

pair<double, vector<u32>> astar(const Graph& G, u32 start_id, u32 target_id) {
    u32 s = get_index(G, start_id);
    u32 t = get_index(G, target_id);
    
    if (s == UINT32_MAX || t == UINT32_MAX) {
        return {-1.0, {}};
    }
    
    if (s == t) {
        return {0.0, {start_id}};
    }
    
    auto h = [&](u32 idx) -> double {
        return haversine(G.lat[idx], G.lon[idx], G.lat[t], G.lon[t]);
    };
    
    vector<double> g_score(G.n, INF_DIST);
    vector<i32> parent(G.n, -1);
    g_score[s] = 0.0;
    
    using PQItem = tuple<double, double, u32>;
    priority_queue<PQItem, vector<PQItem>, greater<PQItem>> pq;
    
    pq.emplace(h(s), 0.0, s);
    
    while (!pq.empty()) {
        auto [f, g, u] = pq.top();
        pq.pop();
        
        if (g > g_score[u] + 1e-9) continue;
        
        if (u == t) break;
        
        u64 start_edge = G.offset[u];
        u64 end_edge = G.offset[u + 1];
        
        for (u64 e = start_edge; e < end_edge; ++e) {
            u32 v = G.edge_to[e];
            double w = G.edge_weight[e];
            
            double new_g = g_score[u] + w;
            
            if (new_g + 1e-9 < g_score[v]) {
                g_score[v] = new_g;
                parent[v] = (i32)u;
                pq.emplace(new_g + h(v), new_g, v);
            }
        }
    }

    if (g_score[t] >= INF_DIST / 2.0) {
        return {-1.0, {}};
    }

    vector<u32> path;
    i32 cur = (i32)t;
    while (cur != -1) {
        path.push_back(G.node_ids[cur]);
        cur = parent[cur];
    }
    reverse(path.begin(), path.end());
    
    return {g_score[t], path};
}


void do_search(const string& graph_file, const string& input_file, 
               const string& output_file, bool full_output) {
    
    Graph G = load_graph(graph_file);
    
    ifstream fin(input_file);
    if (!fin) throw runtime_error("Cannot open input file: " + input_file);
    
    ofstream fout(output_file);
    if (!fout) throw runtime_error("Cannot open output file: " + output_file);
    
    fout << fixed << setprecision(6);
    
    u32 start_id, target_id;
    u64 query_count = 0;
    
    while (fin >> start_id >> target_id) {
        query_count++;
        
        auto [dist, path] = astar(G, start_id, target_id);
        
        if (dist < 0) {
            if (full_output) {
                fout << "-1 0\n";
            } else {
                fout << "-1\n";
            }
        } else {
            if (full_output) {
                fout << dist << ' ' << path.size();
                for (u32 id : path) {
                    fout << ' ' << id;
                }
                fout << '\n';
            } else {
                fout << dist << '\n';
            }
        }
    }
    
    fin.close();
    fout.close();
    
    cerr << "[search] Done! Processed " << query_count << " queries\n";
}



int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    try {
        Args a = parse_args(argc, argv);
        
        if (a.mode == "preprocess") {
            if (a.nodes_file.empty() || a.edges_file.empty() || a.graph_file.empty()) {
                cerr << "Usage: prog preprocess --nodes <file> --edges <file> --output <file>\n";
                return 1;
            }
            auto start = chrono::high_resolution_clock::now();
            do_preprocess(a.nodes_file, a.edges_file, a.graph_file);
            auto end = chrono::high_resolution_clock::now();
            double time_ms = chrono::duration_cast<chrono::milliseconds>(end - start).count() / 1000.0;
            cerr << "Preprocess done in " << time_ms << "ms\n";
        } else if (a.mode == "search") {
            if (a.graph_file.empty() || a.input_file.empty() || a.output_file.empty()) {
                cerr << "Usage: prog search --graph <file> --input <file> --output <file> [--full-output]\n";
                return 1;
            }
            auto start = chrono::high_resolution_clock::now();
            do_search(a.graph_file, a.input_file, a.output_file, a.full_output);
            auto end = chrono::high_resolution_clock::now();
            double time_ms = chrono::duration_cast<chrono::milliseconds>(end - start).count() / 1000.0;
            cerr << "Search done in " << time_ms << "ms\n";
        } else {
            cerr << "Unknown mode: " << a.mode << "\n";
            cerr << "Use 'preprocess' or 'search'\n";
            return 1;
        }
        
    } catch (const exception& ex) {
        cerr << "Error: " << ex.what() << "\n";
        return 2;
    }
    
    return 0;
}
