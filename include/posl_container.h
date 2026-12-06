#ifndef SEQUENTIAL_CONTAINER_H
#define SEQUENTIAL_CONTAINER_H

#include <iostream>
#include <stdexcept>
#include <initializer_list>

// ==================== ПОСЛЕДОВАТЕЛЬНЫЙ КОНТЕЙНЕР С РЕЗЕРВИРОВАНИЕМ ====================
template <typename T> // шаблон
class posled {
  private:
    T* data_; // сами данные
    size_t size_; // размер заполненных ячеек контейнера
    size_t capacity_; // всего выделено

    void reserve(size_t new_capacity) { // расширение контейнера
      if (new_capacity <= capacity_) return;

      T* new_data = new T[new_capacity];
      try {
        for (size_t i = 0; i < size_; ++i) {
          new_data[i] = std::move(data_[i]);
        }
      }
      catch (...) {
        delete[] new_data;
        throw;
      }

      delete[] data_;
      data_ = new_data;
      capacity_ = new_capacity;
    }

  public:
    // Итератор для последовательного контейнера
    class Iterator {
      private:
        T* ptr_;
      public:
        explicit Iterator(T* ptr) : ptr_(ptr) {} // без неявного преобразования

        T& operator*() { return *ptr_; }
        T* operator->() { return ptr_; }

        Iterator& operator++() {
          ++ptr_;
          return *this;
        }

        Iterator operator++(int) {
          Iterator temp = *this;
          ++ptr_;
          return temp;
        }

        bool operator==(const Iterator& other) const { return ptr_ == other.ptr_; }
        bool operator!=(const Iterator& other) const { return ptr_ != other.ptr_; }
    };

    posled() : data_(nullptr), size_(0), capacity_(0) {}

    explicit posled(size_t size) 
      : size_(size), capacity_(size){
        data_ = new T[capacity_];
        for (size_t i = 0; i < size_; ++i) {
          data_[i] = T();
        }
      }

    posled(std::initializer_list<T> init) 
      : size_(init.size()), capacity_(init.size()){
        data_ = new T[capacity_];
        size_t i = 0;
        for (const auto& item : init) {
          data_[i++] = item;
        }
      }

    // Конструктор перемещения
    posled(posled&& other) noexcept 
      : data_(other.data_), 
      size_(other.size_), 
      capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
      }

    // Оператор присваивания с перемещением
    posled& operator=(posled&& other) noexcept {
      if (this != &other) {
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
      }
      return *this;
    }

    ~posled() {
      delete[] data_;
    }

    // Копирование запрещено для простоты
    posled(const posled&) = delete;
    posled& operator=(const posled&) = delete;

    T& operator[](size_t index) {
      if (index >= size_) {
        throw std::out_of_range("Index out of range");
      }
      return data_[index];
    }

    const T& operator[](size_t index) const {
      if (index >= size_) {
        throw std::out_of_range("Index out of range");
      }
      return data_[index];
    }

    T& at(size_t index) {
      if (index >= size_) {
        throw std::out_of_range("Index out of range");
      }
      return data_[index];
    }

    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }

    void push_back(const T& value) {
      if (size_ >= capacity_) {
        reserve(capacity_ == 0 ? 1 : capacity_ * 2);
      }
      data_[size_++] = value;
    }

    void push_back(T&& value) {
      if (size_ >= capacity_) {
        reserve(capacity_ == 0 ? 1 : (capacity_ * 2));
      }
      data_[size_++] = std::move(value);
    }

    void insert(size_t index, const T& value) {
      if (index > size_) {
        throw std::out_of_range("Index out of range");
      }

      if (size_ >= capacity_) {
        reserve(capacity_ == 0 ? 1 : (capacity_ * 2));
      }

      for (size_t i = size_; i > index; --i) {
        data_[i] = std::move(data_[i - 1]);
      }
      data_[index] = value;
      size_++;
    }

    void insert(size_t index, T&& value) {
      if (index > size_) {
        throw std::out_of_range("Index out of range");
      }

      if (size_ >= capacity_) {
        reserve(capacity_ == 0 ? 1 : (capacity_ * 2));
      }

      for (size_t i = size_; i > index; --i) {
        data_[i] = std::move(data_[i - 1]);
      }
      data_[index] = std::move(value);
      size_++;
    }

    void pop_back() {
      if (size_ == 0) {
        throw std::length_error("Container is empty");
      }
      size_--;
    }

    void erase(size_t index) {
      if (index >= size_) {
        throw std::out_of_range("Index out of range");
      }

      for (size_t i = index; i < size_ - 1; ++i) {
        data_[i] = std::move(data_[i + 1]);
      }
      size_--;
    }

    void shrink_to_fit() {
      if (size_ == 0) {
        delete[] data_;
        data_ = nullptr;
        capacity_ = 0;
        return;
      }

      if (size_ < capacity_) {
        T* new_data = new T[size_];
        for (size_t i = 0; i < size_; ++i) {
          new_data[i] = data_[i];
        }
        delete[] data_;
        data_ = new_data;
        capacity_ = size_;
      }
    }

    void clear() {
      size_ = 0;
      delete[] data_;
      data_ = nullptr;
      capacity_ = 0;
    }

    Iterator begin() { return Iterator(data_); }
    Iterator end() { return Iterator(data_ + size_); }

    void print() const {
      for (size_t i = 0; i < size_; ++i) {
        std::cout << data_[i];
        if (i < size_ - 1) std::cout << " ";
      }
      std::cout << std::endl;
    }
};

#endif // SEQUENTIAL_CONTAINER_H