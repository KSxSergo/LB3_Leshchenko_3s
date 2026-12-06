#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <iostream>
#include <stdexcept>
#include <initializer_list>

// ==================== ДВУНАПРАВЛЕННЫЙ СПИСОК ====================
template<typename T>
class DoublyLinkedList {
  private:
    struct Node {
      T data;
      Node* prev;
      Node* next;

      explicit Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
      explicit Node(T&& value) : data(std::move(value)), prev(nullptr), next(nullptr) {}
    };

    Node* head_;
    Node* tail_;
    size_t size_;

  public:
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

        Iterator& operator--() {
          if (current_) current_ = current_->prev;
          return *this;
        }

        Iterator operator--(int) {
          Iterator temp = *this;
          if (current_) current_ = current_->prev;
          return temp;
        }

        bool operator==(const Iterator& other) const { return current_ == other.current_; }
        bool operator!=(const Iterator& other) const { return current_ != other.current_; }
    };
    
    // Конструктор
    DoublyLinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}

    // Конструктор с initializer_list
    DoublyLinkedList(std::initializer_list<T> init) : head_(nullptr), tail_(nullptr), size_(0) {
      for (const auto& item : init) {
        push_back(item);
      }
    }

    // Деструктор
    ~DoublyLinkedList() {
      clear();
    }

    void clear() {
      Node* current = head_;
      while (current) {
        Node* next = current->next;
        delete current;
        current = next;
      }
      head_ = nullptr;
      tail_ = nullptr;
      size_ = 0;
    }

    // Добавление в конец
    void push_back(const T& value) {
      Node* new_node = new Node(value);

      if (size_ == 0) {
        head_ = new_node;
        tail_ = new_node;
      }
      else {
        new_node->prev = tail_;
        tail_->next = new_node;
        tail_ = new_node;
      }
      size_++;
    }

    // Добавление в начало
    void push_front(const T& value) {
      Node* new_node = new Node(value);

      if (size_ == 0) {
        head_ = new_node;
        tail_ = new_node;
      }
      else {
        new_node->next = head_;
        head_->prev = new_node;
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

      Node* current = get_node(index);
      Node* new_node = new Node(value);

      new_node->prev = current->prev;
      new_node->next = current;
      current->prev->next = new_node;
      current->prev = new_node;

      size_++;
    }

    // Удаление элемента
    void erase(size_t index) {
      if (index >= size_) {
        throw std::out_of_range("Index out of range");
      }

      Node* current = get_node(index);

      if (current->prev) {
        current->prev->next = current->next;
      }
      else {
        head_ = current->next;
      }

      if (current->next) {
        current->next->prev = current->prev;
      }
      else {
        tail_ = current->prev;
      }

      delete current;
      size_--;
    }

    // Доступ по индексу
    T& operator[](size_t index) {
      return get_node(index)->data;
    }

    const T& operator[](size_t index) const {
      return get_node(index)->data;
    }

    // Размер
    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    Iterator begin() { return Iterator(head_); }
    Iterator end() { return Iterator(nullptr); }

    // Получение узла по индексу
    Node* get_node(size_t index) const {
      if (index >= size_) {
        throw std::out_of_range("Index out of range");
      }

      // Оптимизация: идем с начала или с конца
      if (index < size_ / 2) {
        Node* current = head_;
        for (size_t i = 0; i < index; ++i) {
          current = current->next;
        }
        return current;
      }
      else {
        Node* current = tail_;
        for (size_t i = size_ - 1; i > index; --i) {
          current = current->prev;
        }
        return current;
      }
    }

    // Вывод содержимого
    void print() const {
      Node* current = head_;
      while (current) {
        std::cout << current->data;
        if (current->next) std::cout << " ";
        current = current->next;
      }
      std::cout << std::endl;
    }
};

#endif // DOUBLY_LINKED_LIST_H