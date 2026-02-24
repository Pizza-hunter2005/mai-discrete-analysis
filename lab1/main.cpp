#include <array>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iostream>
#include <vector>
#include <string>


struct FileRecord {
    uint64_t key;
    size_t offset;
    size_t length;
};

void radixSort(std::vector<FileRecord>& records) {
    if (records.size() < 2) return;
    
    uint64_t max_key = records[0].key;
    for (const auto& r : records) {
        if (r.key > max_key) max_key = r.key;
    }
    
    const int digits = max_key == 0 ? 1 : log10(max_key) + 1;
    std::vector<FileRecord> temp(records.size());
    std::array<size_t, 10> counts{};
    
    for (int d = 0; d < digits; ++d) {
        counts.fill(0);
        for (const auto& r : records) {
            int digit = (r.key / static_cast<uint64_t>(pow(10, d))) % 10;
            ++counts[digit];
        }
        for (size_t i = 1; i < 10; ++i) counts[i] += counts[i-1];
        for (int i = records.size()-1; i >= 0; --i) {
            int digit = (records[i].key / static_cast<uint64_t>(pow(10, d))) % 10;
            temp[--counts[digit]] = records[i];
        }
        records.swap(temp);
    }
}

void generateTestFile(const std::string& filename, int num_records) {
    std::ofstream out(filename);
    for (int i = 0; i < num_records; ++i) {
        int country = rand() % 100;
        int city = rand() % 1000;
        int number = rand() % 1000000;
        out << "+" << country << "-" << city << "-" << number << "\tValue" << i << "\n";
    }
}

void runTest(const std::string& test_name, int num_records) {
    std::cout << "Running test: " << test_name << " (" << num_records << " records) ";
    generateTestFile("input.txt", num_records);
    
    auto start = std::chrono::high_resolution_clock::now();
    
    std::ifstream file("input.txt", std::ios::binary | std::ios::ate);
    size_t file_size = file.tellg();
    std::vector<char> file_data(file_size);
    file.seekg(0);
    file.read(file_data.data(), file_size);
    
    std::vector<FileRecord> records;
    size_t pos = 0;
    while (pos < file_size) {
        size_t line_start = pos;
        uint64_t key = 0;
        bool in_number = false;
        
        while (pos < file_size && file_data[pos] != '\n') {
            if (file_data[pos] == '\t') in_number = false;
            else if (file_data[pos] == '+') in_number = true;
            if (in_number && file_data[pos] >= '0' && file_data[pos] <= '9') {
                key = key * 10 + (file_data[pos] - '0');
            }
            pos++;
        }
        
        if (key != 0) records.push_back({key, line_start, pos - line_start});
        if (pos < file_size && file_data[pos] == '\n') pos++;
    }
    
    radixSort(records);
    
    std::ofstream out("output.txt", std::ios::binary);
    for (const auto& r : records) {
        out.write(&file_data[r.offset], r.length);
        out.put('\n');
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << duration.count() << " ms\n";
}

int main() {
    runTest("Small test", 100);
    runTest("Medium test", 10'000);
    runTest("Large test", 100'000); 
    runTest("Very large test", 1'000'000); 
    runTest("Extreme test", 10'000'000); 
    
    return 0;
}