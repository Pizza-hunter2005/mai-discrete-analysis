#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <random>
#include <chrono>
#include <algorithm> 
#include <cstdint>

class AVLTree {
private:
    struct Node {
        std::string key;
        uint64_t value;
        Node* left;
        Node* right;
        int height;

        Node(const std::string& key, const uint64_t& value) 
            : key(key), value(value), left(nullptr), right(nullptr), height(1) {}
    };

    Node* root; // корень

    // Высота узла
    int height(Node* n) const {
        return n? n->height : 0;
    }

    // Рассчет баланса узла
    int getBalance(Node* n) const {
        return n ? height(n->left) - height(n->right) : 0;
    }

    // Обновление высоты узла
    void updateHeight(Node* n) {
        int hl = height(n->left);
        int hr = height(n->right);
        n->height = (hl > hr ? hl : hr) + 1;
    }

    // Правое вращение вокруг узла b
    Node* rotateRight(Node* b) {
        Node* a = b->left;
        b -> left = a->right;
        a -> right = b;
        updateHeight(b);
        updateHeight(a);
        return a;
    }

    // Левое вращение вокруг узла a
    Node* rotateLeft(Node* a) {
        Node* b = a->right;
        a->right = b-> left;
        b->left = a;
        updateHeight(a);
        updateHeight(b);
        return b;
    }

    // Балансировка 
    Node* balance(Node* node) {
        updateHeight(node);
        int bf = getBalance(node);

        if (bf > 1) {
            if (getBalance(node->left) < 0)
                node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        if (bf < -1) {
            if (getBalance(node->right) > 0)
                node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }


    // Рекурсивная вставка (inserted = true значит, что узел уже в дереве)
    Node* insert(Node* node, const std::string& key, uint64_t value, bool& inserted) {
        inserted = false;
        if (!node) {
            inserted = true;
            return new Node(key, value);
        }
        else if (key < node->key) {
            node->left = insert(node->left, key, value, inserted);
        }
        else if (key > node->key) {
            node->right = insert(node->right, key, value, inserted);
        }
        else {
            return node;
        }
        return balance(node);
    }

    //  Минимум в дереве
    Node* findMin(Node* node) const {
        while (node->left) {
            node = node->left;
        }
        return node;
    }


    // Рекурсивное удаление (removed = true значит, что узел успешно удален)
    Node* remove(Node* node, const std::string& key, bool& removed) {
        if (!node) {
            removed = false;
            return nullptr;
        }
        if (key < node->key) {
            node->left  = remove(node->left,  key, removed);
        } else if (key > node->key) {
            node->right = remove(node->right, key, removed);
        } else {
            removed = true;
            if (!node->left || !node->right) {
                Node* child = node->left ? node->left : node->right;
                delete node;
                return child;      
            }
            Node* temp = findMin(node->right);
            node->key = temp->key;
            node->value = temp->value;
            node->right = remove(node->right, temp->key, removed);
        }

        return balance(node);
    }


    // Поиск по ключу
    const Node* find(const Node* node, const std::string& key, bool& found) const {
        if (!node) {
            found = false;
            return nullptr;
        }
            
        if (key < node->key)
            return find(node->left, key, found);
        else if (node->key < key)
            return find(node->right, key, found);
        else{
            found = true;
            return node;
        }
    }

    // Вывод дерева
    void print(Node* node, const std::string& prefix = "", bool isLeft = true) {
        if (!node) return;
        
        std::cout << prefix;
        std::cout << (isLeft ? "├──" : "└──");
        std::cout << node->key << "[" << node->value << "]" << std::endl;
        
        print(node->left, prefix + (isLeft ? "│   " : "    "), true);
        print(node->right, prefix + (isLeft ? "│   " : "    "), false);
    }

    // Очистка дерева
    void clear(Node* node) {
        if (node) {
            clear(node->left);
            clear(node->right);
            delete node;
        }
    }

    // Сохранение в бинарный файл
    void serialize(Node* node, std::ofstream& out) const {
        if (!node) return;
        if (!out) {
            std::cout << "ERROR: Cannot open file";
            return;
        }
        size_t keySize = node->key.size();
        out.write(reinterpret_cast<const char*>(&keySize), sizeof(keySize));
        out.write(node->key.c_str(), keySize);
        out.write(reinterpret_cast<const char*>(&node->value), sizeof(node->value));

        serialize(node->left, out);
        serialize(node->right, out);
    }

    // Распаковка бинарного файла
    void deserialize(std::ifstream& ifs) {
        while (ifs.peek() != EOF) {
            size_t len;
            if (!ifs.read(reinterpret_cast<char*>(&len), sizeof(len))) break;
            std::string key(len, ' ');
            ifs.read(&key[0], len);
            uint64_t value;
            ifs.read(reinterpret_cast<char*>(&value), sizeof(value));
            Insert(key, value);
        }
    }


public:
    AVLTree() : root(nullptr) {}
    ~AVLTree() { clear(root); }

    // Вставка ключа и значения в словарь
    std::string Insert(const std::string& key, uint64_t value) {
        bool inserted = false;
        root = insert(root, key, value, inserted);
        return inserted ? "OK" : "Exist";
    }

    // Удаление по ключу
    std::string Remove(const std::string& key) {
        bool removed = false;
        root = remove(root, key, removed);
        return removed ? "OK" : "NoSuchWord";
    }

    // Поиск по ключу
    std::string Search(const std::string& key) const {
        bool found = false;
        const Node* node = find(root, key, found);
        return found ? ("OK: " + std::to_string(node->value)) : "NoSuchWord";
    }
    

    void Print() { print(root, "", true); }

    void Save(const std::string& path) const {
        std::ofstream file(path, std::ios::binary | std::ios::trunc);
        serialize(root, file);
    }

    void Load(const std::string& path) {
        std::ifstream file(path, std::ios::binary);
        if (!file) {
            std::cout << "ERROR: Cannot open file";
            return;
        }
        Clear();
        deserialize(file);
        
        if (!file.eof() && file.fail()) {
            std::cout << "ERROR: File read error";
        }
    }

    void Clear() {
        clear(root);
        root = nullptr;
    }
};


void generateTestData(std::vector<std::pair<std::string, uint64_t>>& data, int num_records) {
    std::mt19937_64 rng(42); // фиксированный сид для воспроизводимости
    std::uniform_int_distribution<uint64_t> dist_value(1, 1'000'000'000);
    
    for (int i = 0; i < num_records; ++i) {
        std::string key = "key" + std::to_string(i);
        uint64_t value = dist_value(rng);
        data.emplace_back(key, value);
    }

    // Перемешиваем, чтобы вставки шли в случайном порядке
    std::shuffle(data.begin(), data.end(), rng);
}

void runTest(const std::string& test_name, int num_records) {
    std::cout << "Running test: " << test_name << " (" << num_records << " records)... ";

    std::vector<std::pair<std::string, uint64_t>> data;
    generateTestData(data, num_records);

    AVLTree tree;

    auto start = std::chrono::high_resolution_clock::now();

    // Вставка всех элементов
    for (const auto& [key, value] : data) {
        tree.Insert(key, value);
    }

    // Поиск половины элементов
    for (int i = 0; i < num_records / 2; ++i) {
        tree.Search(data[i].first);
    }

    // Удаление четверти элементов
    for (int i = 0; i < num_records / 4; ++i) {
        tree.Remove(data[i].first);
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

    return 0;
}
