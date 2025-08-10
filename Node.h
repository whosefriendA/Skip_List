#include <vector>

template<typename K, typename V>
struct Node {
    K key;
    V value;
    std::vector<Node<K, V>*> forward;

    Node(K k, V v, int level) : key(k), value(v), forward(level, nullptr) {}
};