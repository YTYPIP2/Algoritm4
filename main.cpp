#include <iostream>
#include <stdexcept>

template <class T>
class SinglyLinkedList {
    struct Node {
        T value;
        Node* next;
    };

    Node* head = nullptr;
    Node* tail = nullptr;

    // печать после рекурсии
    static void printReverse(const Node* node) {
        if (node == nullptr)
            return;
        printReverse(node->next);
        std::cout << ' ' << node->value;
    }

public:
    SinglyLinkedList() = default;
    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    ~SinglyLinkedList() {
        while (head != nullptr) {
            Node* old = head;
            head = head->next;
            delete old;
        }
    }

    void push_front(const T& value) {
        head = new Node{value, head};
        if (tail == nullptr)
            tail = head;
    }

    void push_back(const T& value) {
        Node* node = new Node{value, nullptr};
        if (tail == nullptr)
            head = node;
        else
            tail->next = node;
        tail = node;
    }

    T pop_back() {
        if (head == nullptr)
            throw std::out_of_range("Empty list");
        T value = tail->value;
        if (head == tail) {
            delete tail;
            head = tail = nullptr;
        } else {
            // поиск предыдущего узла
            Node* previous = head;
            while (previous->next != tail)
                previous = previous->next;
            delete tail;
            tail = previous;
            tail->next = nullptr;
        }
        return value;
    }

    void print() const {
        for (const Node* node = head; node != nullptr; node = node->next)
            std::cout << ' ' << node->value;
        std::cout << '\n';
    }

    void printReverse() const {
        printReverse(head);
        std::cout << '\n';
    }
};

int main() {
    SinglyLinkedList<int> numbers;
    numbers.push_back(20);
    numbers.push_front(10);
    numbers.push_back(30);
    numbers.push_back(40);

    std::cout << "Forward:";
    numbers.print();
    std::cout << "Reverse:";
    numbers.printReverse();
    std::cout << "Still forward:";
    numbers.print();
    std::cout << "Removed: " << numbers.pop_back() << '\n';
    std::cout << "After:";
    numbers.print();

    SinglyLinkedList<int> single;
    single.push_front(7);
    std::cout << "Single removed: " << single.pop_back() << '\n';
    try {
        single.pop_back();
    } catch (const std::out_of_range& error) {
        std::cout << "Error: " << error.what() << '\n';
    }
}
