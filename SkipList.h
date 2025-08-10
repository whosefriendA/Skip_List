#pragma once

#include <vector>
#include <random>
#include <iostream>
#include <functional>

template<typename K, typename V>
struct Node {
    K key;
    V value;
    std::vector<Node<K, V>*> forward;

    Node(K k, V v, int level) : key(k), value(v), forward(level, nullptr) {}
};

template<typename K, typename V, typename Compare = std::less<K>>
class SkipList {
public:
    explicit SkipList(int max_level = 16);
    ~SkipList();

    void insert(const K& key, const V& value);
    bool search(const K& key, V& value) const;
    void erase(const K& key);
    void display() const;

private:
    int random_level();
    
    const int _max_level;
    int _current_level;
    Node<K, V>* _head;

    std::mt19937 _generator;
    std::uniform_real_distribution<double> _distribution;
    Compare _compare;
};

template<typename K, typename V, typename Compare>
SkipList<K, V, Compare>::SkipList(int max_level)
    : _max_level(max_level),
      _current_level(1),
      _generator(std::random_device{}()),
      _distribution(0.0, 0.5) {
    _head = new Node<K, V>(K{}, V{}, _max_level);
}

template<typename K, typename V, typename Compare>
SkipList<K, V, Compare>::~SkipList() {
    Node<K, V>* current = _head->forward[0];
    while (current != nullptr) {
        Node<K, V>* next = current->forward[0];
        delete current;
        current = next;
    }
    delete _head;
}

template<typename K, typename V, typename Compare>
int SkipList<K, V, Compare>::random_level() {
    int level = 1;
    while (_distribution(_generator) < 0.5 && level < _max_level) {
        level++;
    }
    return level;
}

template<typename K, typename V, typename Compare>
void SkipList<K, V, Compare>::insert(const K& key, const V& value) {
    std::vector<Node<K, V>*> update(_max_level, nullptr);
    Node<K, V>* current = _head;

    for (int i = _current_level - 1; i >= 0; i--) {
        while (current->forward[i] != nullptr && _compare(current->forward[i]->key, key)) {
            current = current->forward[i];
        }
        update[i] = current;
    }

    Node<K, V>* next_node = current->forward[0];

    if (next_node != nullptr && !_compare(next_node->key, key) && !_compare(key, next_node->key)) {
        next_node->value = value;
        return;
    }

    int new_level = random_level();

    if (new_level > _current_level) {
        for (int i = _current_level; i < new_level; i++) {
            update[i] = _head;
        }
        _current_level = new_level;
    }

    Node<K, V>* new_node = new Node<K, V>(key, value, new_level);
    
    for (int i = 0; i < new_level; i++) {
        new_node->forward[i] = update[i]->forward[i];
        update[i]->forward[i] = new_node;
    }
}

template<typename K, typename V, typename Compare>
bool SkipList<K, V, Compare>::search(const K& key, V& value) const {
    Node<K, V>* current = _head;

    for (int i = _current_level - 1; i >= 0; i--) {
        while (current->forward[i] != nullptr && _compare(current->forward[i]->key, key)) {
            current = current->forward[i];
        }
    }

    current = current->forward[0];

    if (current != nullptr && !_compare(current->key, key) && !_compare(key, current->key)) {
        value = current->value;
        return true;
    }

    return false;
}

template<typename K, typename V, typename Compare>
void SkipList<K, V, Compare>::erase(const K& key) {
    std::vector<Node<K, V>*> update(_max_level, nullptr);
    Node<K, V>* current = _head;

    for (int i = _current_level - 1; i >= 0; i--) {
        while (current->forward[i] != nullptr && _compare(current->forward[i]->key, key)) {
            current = current->forward[i];
        }
        update[i] = current;
    }

    Node<K, V>* node_to_delete = current->forward[0];

    if (node_to_delete == nullptr || _compare(node_to_delete->key, key) || _compare(key, node_to_delete->key)) {
        return;
    }

    for (int i = 0; i < node_to_delete->forward.size(); i++) {
        update[i]->forward[i] = node_to_delete->forward[i];
    }
    
    delete node_to_delete;

    while (_current_level > 1 && _head->forward[_current_level - 1] == nullptr) {
        _current_level--;
    }
}

template<typename K, typename V, typename Compare>
void SkipList<K, V, Compare>::display() const {
    std::cout << "\n--- Skip List ---" << std::endl;
    for (int i = _current_level - 1; i >= 0; i--) {
        std::cout << "Level " << i << ": H -> ";
        Node<K, V>* node = _head->forward[i];
        while (node != nullptr) {
            std::cout << "(" << node->key << ":" << node->value << ") -> ";
            node = node->forward[i];
        }
        std::cout << "nullptr" << std::endl;
    }
    std::cout << "-----------------" << std::endl;
}