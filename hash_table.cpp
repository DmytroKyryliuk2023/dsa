#include <iostream>
#include <string>

using namespace std;

// Визначення класу елементу хеш-таблиці
class HashItem {
public:
  string key; 
  string value; 
  HashItem* next;

  HashItem(const string& key, const string& value) : key(key), value(value), next(nullptr) {}
};

// Визначення класу хеш-таблиці
class HashTable {
private:
  static const int SIZE = 10;
  HashItem** table;

public:
  HashTable() {
    table = new HashItem * [SIZE]();
    for (int i = 0; i < SIZE; ++i) {
      table[i] = nullptr;
    }
  }

  // Функція хешування
  int hashFunction(const string& key) {
    int sum = 0;
    for (char c : key) {
      sum += c;
    }
    return sum % SIZE;
  }

  // Функція вставки елементу в хеш-таблицю
  void insert(const string& key, const string& value) {
    int hash = hashFunction(key);
    HashItem* newItem = new HashItem(key, value);
    if (table[hash] == nullptr) {
      table[hash] = newItem;
    }
    else {
      HashItem* temp = table[hash];
      while (temp->next != nullptr) {
        temp = temp->next;
      }
      temp->next = newItem;
    }
  }

  // Функція видалення елементу з хеш-таблиці
  void remove(const string& key) {
    int hash = hashFunction(key);
    HashItem* curr = table[hash];
    HashItem* prev = nullptr;
    while (curr != nullptr && curr->key != key) {
      prev = curr;
      curr = curr->next;
    }
    if (curr == nullptr) {
      cout << "Елемент з ключем " << key << " не знайдено" << endl;
      return;
    }
    if (prev == nullptr) {
      table[hash] = curr->next;
    }
    else {
      prev->next = curr->next;
    }
    delete curr;
    cout << "Елемент з ключем " << key << " видалено" << endl;
  }

  // Пошук контакту за ім'ям
  void search(const string& key) {
    int hash = hashFunction(key);
    HashItem* curr = table[hash];
    while (curr != nullptr) {
      if (curr->key == key) {
        cout << "Номер телефону для контакту " << key << ": " << curr->value << endl;
        return;
      }
      curr = curr->next;
    }
    cout << "Контакт з ім'ям " << key << " не знайдено" << endl;
  }

  // Виведення хеш-таблиці на екран
  void display() {
    for (int i = 0; i < SIZE; ++i) {
      HashItem* temp = table[i];
      cout << i << ": ";
      while (temp != nullptr) {
        cout << "[" << temp->key << ", " << temp->value << "] ";
        temp = temp->next;
      }
      cout << endl;
    }
  }
};

int main() {
  HashTable phoneBook;

  // Додавання контактів
  phoneBook.insert("John", "123456789");
  phoneBook.insert("Peter", "987654321");
  phoneBook.insert("Maria", "456123789");

  phoneBook.insert("Oleg", "466123789");

  // Пошук контактів
  phoneBook.search("John");
  phoneBook.search("Oleg");

  // Видалення контакту
  phoneBook.remove("Peter");

  // Виведення телефонної книги
  phoneBook.display();

  return 0;
}