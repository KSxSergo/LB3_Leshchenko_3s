#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H

#include <iostream>
#include <stdexcept>
#include <initializer_list>

// ==================== ОДНОНАПРАВЛЕННЫЙ СПИСОК ====================
template<typename T>
class SinglyLinkedList {
  private:
    struct Node {
      T data;
      Node* next;

      Node(const T& value) : data(value), next(nullptr) {}
      Node(T&& value) : data(std::move(value)), next(nullptr) {}
    };

    Node* head_;
    Node* tail_;
    size_t size_;

  public:
    // Итератор для однонаправленного списка
    class Iterator {
      private:
        Node* current_;
      public:
        explicit Iterator(Node* node) : current_(node) {}

        T& operator*() { return current_->data; }
        T* operator->() { return &current_->data; }

        Iterator& operator++() {
          if (current_) current_ = current_->next;
          return *this;
        }

        Iterator operator++(int) {
          Iterator temp = *this;
          if (current_) current_ = current_->next;
          return temp;
        }

        bool operator==(const Iterator& other) const { return current_ == other.current_; }
        bool operator!=(const Iterator& other) const { return current_ != other.current_; }
    };

    SinglyLinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}

    SinglyLinkedList(std::initializer_list<T> init) : head_(nullptr), tail_(nullptr), size_(0) {
      for (const auto& item : init) {
        push_back(item);
      }
    }

    // Конструктор перемещения
    SinglyLinkedList(SinglyLinkedList&& other) noexcept 
      : head_(other.head_), tail_(other.tail_), size_(other.size_) {
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
      }

    // Оператор присваивания с перемещением
    SinglyLinkedList& operator=(SinglyLinkedList&& other) noexcept {
      if (this != &other) {
        clear();
        head_ = other.head_;
        tail_ = other.tail_;
        size_ = other.size_;
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
      }
      return *this;
    }

    ~SinglyLinkedList() {
      clear();
    }

    // Копирование запрещено для простоты
    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    void push_back(const T& value) {
      Node* new_node = new Node(value);
      if (empty()) {
        head_ = tail_ = new_node;
      }
      else {
        tail_->next = new_node;
        tail_ = new_node;
      }
      size_++;
    }

    void push_back(T&& value) {
      Node* new_node = new Node(value);
      if (empty()) {
        head_ = tail_ = new_node;
      }
      else {
        tail_->next = new_node;
        tail_ = new_node;
      }
      size_++;
    }

    void push_front(const T& value) {
      Node* new_node = new Node(value);
      if (empty()) {
        head_ = tail_ = new_node;
      }
      else {
        new_node->next = head_;
        head_ = new_node;
      }
      size_++;
    }

    void push_front(T&& value) {
      Node* new_node = new Node(std::move(value));
      if (empty()) {
        head_ = tail_ = new_node;
      }
      else {
        new_node->next = head_;
        head_ = new_node;
      }
      size_++;
    }

    void insert(size_t index, const T& value) {
      if (index > size_) {
        throw std::out_of_range("Index out of range");
      }

      if (index == 0) {
        push_front(value);
        return;
      }

      if (index == size_) {
        push_back(value);
        return;
      }

      Node* prev = get_node(index - 1);
      Node* new_node = new Node(value);
      new_node->next = prev->next;
      prev->next = new_node;

      size_++;
    }

    void insert(size_t index, T&& value) {
      if (index > size_) {
        throw std::out_of_range("Index out of range");
      }

      if (index == 0) {
        push_front(std::move(value));
        return;
      }

      if (index == size_) {
        push_back(std::move(value));
        return;
      }

      Node* prev = get_node(index - 1);
      Node* new_node = new Node(std::move(value));
      new_node->next = prev->next;
      prev->next = new_node;

      size_++;
    }

    void erase(size_t index) {
      if (index >= size_) {
        throw std::out_of_range("Index out of range");
      }

      if (index == 0) {
        Node* temp = head_;
        head_ = head_->next;
        if (!head_) tail_ = nullptr;
        delete temp;
      }
      else {
        Node* prev = get_node(index - 1);
        Node* to_delete = prev->next;
        prev->next = to_delete->next;
        if (to_delete == tail_) tail_ = prev;
        delete to_delete;
      }
      size_--;
    }

    T& operator[](size_t index) {
      return get_node(index)->data;
    }

    const T& operator[](size_t index) const {
      return get_node(index)->data;
    }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void clear() {
      while (head_) {
        Node* temp = head_;
        head_ = head_->next;
        delete temp;
      }
      tail_ = nullptr;
      size_ = 0;
    }

    Iterator begin() { return Iterator(head_); }
    Iterator end() { return Iterator(nullptr); }

    void print() const {
      Node* current = head_;
      while (current) {
        std::cout << current->data;
        if (current->next) std::cout << " ";
        current = current->next;
      }
      std::cout << std::endl;
    }

  private:
    Node* get_node(size_t index) const {
      if (index >= size_) {
        throw std::out_of_range("Index out of range");
      }

      Node* current = head_;
      for (size_t i = 0; i < index; ++i) {
        current = current->next;
      }
      return current;
    }
};

#endif // SINGLY_LINKED_LIST_H