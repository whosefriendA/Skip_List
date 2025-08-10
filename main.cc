#include "SkipList.h"
#include <string>

int main() {
    std::cout << "--- Test Case 1: <int, std::string> ---" << std::endl;
    SkipList<int, std::string> sl(16);

    sl.insert(10, "Ten");
    sl.insert(5, "Five");
    sl.insert(20, "Twenty");
    sl.insert(15, "Fifteen");
    sl.insert(5, "Cinco");

    sl.display();

    std::string value;
    if (sl.search(15, value)) {
        std::cout << "\nFound key 15, value is: " << value << std::endl;
    } else {
        std::cout << "\nKey 15 not found." << std::endl;
    }

    if (sl.search(100, value)) {
        std::cout << "Found key 100, value is: " << value << std::endl;
    } else {
        std::cout << "Key 100 not found." << std::endl;
    }

    sl.erase(5);
    std::cout << "\nAfter erasing key 5:" << std::endl;
    sl.display();

    std::cout << "\n--- Test Case 2: <std::string, double> ---" << std::endl;
    SkipList<std::string, double> price_list(8);

    price_list.insert("Apple", 1.99);
    price_list.insert("Banana", 0.99);
    price_list.insert("Orange", 2.49);
    price_list.insert("Apple", 2.05); 

    price_list.display();

    double price;
    if (price_list.search("Banana", price)) {
        std::cout << "\nFound key 'Banana', price is: " << price << std::endl;
    }

    return 0;
}