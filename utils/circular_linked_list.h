#include <stdexcept>

template <typename T> class CircularLinkedList {
private:
  struct Node {
    T data;
    Node *next;
    Node *prev;
  };
  Node *head;
  Node *tail;
  int _size;

public:
  CircularLinkedList() {
    this->head = nullptr;
    this->tail = nullptr;
    this->_size = 0;
  }

  ~CircularLinkedList() {
    while (this->head != nullptr && this->_size > 0) {
      Node *temp = this->head;
      this->head = this->head->next;
      delete temp;
      this->_size--;
    }
  }

  void push_back(T data) {
    Node *newNode = new Node{data, nullptr, nullptr};
    if (this->_size == 0) {
      this->head = newNode;
      this->tail = newNode;
      newNode->next = newNode;
      newNode->prev = newNode;
    } else {
      this->tail->next = newNode;
      newNode->prev = this->tail;
      newNode->next = this->head;
      this->head->prev = newNode;
      this->tail = newNode;
    }
    this->_size++;
  }

  T pop_front() {
    if (this->_size == 0) {
      throw std::runtime_error("List is empty");
    }
    Node *temp = this->head;
    T data = temp->data;
    this->head = this->head->next;
    this->head->prev = this->tail;
    this->tail->next = this->head;
    delete temp;
    this->_size--;
    return data;
  }

  T front() {
    if (this->_size == 0) {
      throw std::runtime_error("List is empty");
    }
    return this->head->data;
  }

  T next() {
    if (this->_size == 0) {
      throw std::runtime_error("List is empty");
    }
    Node *prev = this->head;
    this->head = this->head->next;
    this->tail = prev;
    return this->head->data;
  }

  T removeNth(int n) {
    if (this->_size == 0) {
      throw std::runtime_error("List is empty");
    }
    Node *head = this->head;
    for (int i = 0; i < n; i++) {
      head = head->next;
    }
    T data = head->data;
    head->prev->next = head->next;
    head->next->prev = head->prev;
    delete head;
    this->_size--;
    return data;
  }

  int size() { return this->_size; }
};