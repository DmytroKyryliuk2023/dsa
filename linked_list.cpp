#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

template <class T>
struct Element {
    T data; // дані
    Element* next; // наступний елемент
};

// Клас - однозв'язний список
template <class T>
class List {

private:
    Element<T>* begin; // покажчик на голову списку
    Element<T>* end; // покажчик на кінець списку
    int count; // к-сть елементів у списку

    // Внутрішня функція, яка перемотує на задану позицію,
  // використовується у декількох методах
    Element<T>* Move(int index)
    {
        if (count > 0) // якщо є елементи в списку
        {
            // Перемотати на позицію index
            Element<T>* t = begin;
            for (int i = 0; i < index; i++)
                t = t->next;
            return t;
        }
        return nullptr;
    }

public:

    // Конструктор
    List()
    {
        // На початку список пустий
        begin = end = nullptr;
        count = 0;
    }

    void Add(T _data)
    {
        try {
            // 1. Створити новий елемент та заповнити його даними
            Element<T>* elem = new Element<T>;
            elem->data = _data;
            elem->next = nullptr; // останній елемент у списку

            // 2. Додати елемент
            // Визначити, чи елемент перший
            if (begin == nullptr)
            {
                // якщо елемент перший у списку
                begin = end = elem;
            }
            else
            {
                // якщо елемент не перший у списку,
                // то додати його в кінець списку.
                end->next = elem;
                end = elem;
            }

            // 3. Збільшити к-сть елементів у списку
            count++;
        }
        catch (bad_alloc e) {
            // Якщо пам'ять виділити не вдалось, то вивести системне повідомлення
            cout << e.what() << endl;
        }
    }

    // Повернути к-сть елементів у списку
    int Count() { return count; } 

    // Оператор індексування списку як масиву
    T& operator[](int index)
    {
        // Перевірка, чи коректне значення index
        if ((index < 0) || (index > count - 1))
        {
            // Якщо не коректне, то викинути виключення
            throw out_of_range("Incorrect index.");
        }

        // Якщо значення index коректне,
        // то знайти потрібний елемент і повернути його значення
        Element<T>* t = Move(index);

        return t->data;
    }

};

string contextOfFile(string filename) {
  ifstream iF(filename);
  if (!iF.is_open()) {
    cout << "File isn't opened.\n";
    return "";
  }

  ostringstream buffer;
  buffer << iF.rdbuf();  // Зчитує весь вміст файлу у рядковий потік

  return buffer.str();   // Повертає вміст файлу як рядок
}


int main() {
  // cout << contextOfFile("order.txt") << endl;

  string inputString;

  cout << "Введіть рядок з 0 та 1: ";
  cin >> inputString;

  List<char> charList;

  // Копіюю символи з рядка в список
  for (int i = 0; i < inputString.length(); i++) 
      charList.Add(inputString[i]);

  int countZeros = 0;
  int countOnes = 0;

  for (int i = 0; i < charList.Count(); i++) {
      if (charList[i] == '0') {
          countZeros++;
      }
      else if (charList[i] == '1') {
          countOnes++;
      }
      // інакше може бути ігноровано інші символи у рядку
  }
    
  // Виводжу результат
  if (countZeros == countOnes) {
      cout << "Кількість 0 та 1 однакова у введеному рядку.\n";
  }
  else {
      cout << "Кількість 0 та 1 неоднакова у введеному рядку.\n";
  }
  
  return 0;
}