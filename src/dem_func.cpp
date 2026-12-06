#include <iostream>
#include "../include/posl_container.h"
#include "../include/bouble_link_sp.h"
#include "../include/single_link_sp.h"

// ==================== ДЕМОНСТРАЦИЯ ВОЗМОЖНОСТЕЙ ====================
void posledovat() {
  std::cout << "=== SEQUENTIAL CONTAINER ===" << std::endl;
  posled<int> seq;

  // Adding elements
  for (int i = 0; i < 10; i++) {
    seq.push_back(i);
  }
  std::cout << "After adding 0-9: ";
  seq.print();

  std::cout << "Size: " << seq.size() << std::endl;

  // Removing elements
  seq.erase(2); // third element (index 2)
  seq.erase(3); // now fifth element (index 3)
  seq.erase(4); // now seventh element (index 4)
  std::cout << "After removing 3rd, 5th and 7th: ";
  seq.print();

  // Adding to the beginning
  seq.insert(0, 10);
  std::cout << "After adding 10 to the beginning: ";
  seq.print();

  // Adding to the middle
  seq.insert(4, 20);
  std::cout << "After adding 20 to the middle: ";
  seq.print();

  // Adding to the end
  seq.push_back(30);
  std::cout << "After adding 30 to the end: ";
  seq.print();

  // Iterator demonstration
  std::cout << "Iteration using iterators: ";
  for (auto it = seq.begin(); it != seq.end(); ++it) {
    std::cout << *it << " ";
  }
  std::cout << std::endl;

  // Move semantics demonstration
  std::cout << "\n=== MOVE SEMANTICS ===" << std::endl;

  posled<int> original;
  for (int i = 0; i < 5; i++) {
    original.push_back(i * 10);
  }

  posled<int> moved = std::move(original);
  std::cout << "Moved container: ";
  moved.print();
  std::cout << "Original container size: " << original.size() << std::endl;

  // R-value demonstration
  int value = 100;
  moved.push_back(std::move(value));
  std::cout << "After adding r-value: ";
  moved.print();
  std::cout << "Value variable after move: " << value << std::endl;
}

void DoublyList(){
  std::cout << "\n=== DOUBLY LINKED LIST ===" << std::endl;
  DoublyLinkedList<int> dll;

  for (int i = 0; i < 10; i++) {
    dll.push_back(i);
  }
  std::cout << "After adding 0-9: ";
  dll.print();

  std::cout << "Size: " << dll.size() << std::endl;

  dll.erase(2); dll.erase(3); dll.erase(4);
  std::cout << "After removing: ";
  dll.print();

  dll.push_front(10);
  std::cout << "After adding 10 to the beginning: ";
  dll.print();

  dll.insert(4, 20);
  std::cout << "After adding 20 to the middle: ";
  dll.print();

  dll.push_back(30);
  std::cout << "After adding 30 to the end: ";
  dll.print();

  std::cout << std::endl;
}

void SinglyList(){
  std::cout << "\n=== SINGLY LINKED LIST ===" << std::endl;
  SinglyLinkedList<int> sll;

  for (int i = 0; i < 10; i++) {
    sll.push_back(i);
  }
  std::cout << "After adding 0-9: ";
  sll.print();

  std::cout << "Size: " << sll.size() << std::endl;

  sll.erase(2); sll.erase(3); sll.erase(4);
  std::cout << "After removing: ";
  sll.print();

  sll.push_front(10);
  std::cout << "After adding 10 to the beginning: ";
  sll.print();

  sll.insert(4, 20);
  std::cout << "After adding 20 to the middle: ";
  sll.print();

  sll.push_back(30);
  std::cout << "After adding 30 to the end: ";
  sll.print();
}