#include <iostream>
#include <new>
#include <string>
#include <windows.h>
using namespace std;

struct Flat {
  string street;
  int houseNumber;
  int flatNumber;
};

// клас, що реалізує стек у вигляді динамічного масиву
template <typename T>
class STACK
{
private:
  T* stack; // Динамічний масив-вказівник на стек
  int count; // Вершина стеку - к-сть елементів типу T в стеку

public:

  // конструктор за замовчуванням
  STACK()
  {
    stack = nullptr; // необов'язково
    count = 0; // к-сть елементів у стеку визначається за значенням count
  }

  // помістити елемент в стек
  void push(T item)
  {
    T* tmp; // тимчасовий вказівник
    // блок try необхідний для перехоплення виключення, якщо пам'ять не виділиться
    try {
      // вказівник показує на stack (щоб не загубити адресу вказівника stack)
      tmp = stack;
      // виділити пам'ять на 1 елемент більше, ніж було виділено перед цим в стеку
      stack = new T[count + 1];
      // збільшити кількість елементів в стеку на 1
      count++;
      // скопіювати дані з пам'яті, на яку вказує tmp в пам'ять,
       // на яку вказує stack
      for (int i = 0; i < count - 1; i++)
        stack[i] = tmp[i];
      // додати останній елемент
      stack[count - 1] = item;
      // звільнити пам'ять, яка була перед цим виділена для stack,
       // на цю пам'ять вказує tmp
      if (count > 1)
        delete[] tmp;
    }
    catch (bad_alloc e)
    {
      // якщо пам'ять не виділилась
      cout << e.what() << endl;
    }
  }   /*закінчення_методу push*/

  // Витягнути елемент зі стеку
  // При витягуванні елементу зі стеку пам'ять не перевизначається
  T pop()
  {
    if (count == 0)
      return {}; // стек пустий
    count--;
    return stack[count];
  } /*закінчення_методу pop*/

  // Перегляд елементу, що розміщується у вершині стеку
  T Head()
  {
    if (count == 0)
      return {};
    return stack[count - 1];
  }

  // конструктор копіювання STACK(const STACK&) - необхідний для уникнення
  // недоліків побітового копіювання
  STACK(const STACK& st)
  {
    try {
      // 1. Виділити нову ділянку пам'яті для масиву stack
      stack = new T[st.count];
      // 2. Скопіювати дані з st в поточний об'єкт
      count = st.count;
      for (int i = 0; i < count; i++)
        stack[i] = st.stack[i];
    }
    catch (bad_alloc e)
    {
      // якщо пам'ять не виділилась, то вивести відповідне повідомлення
      cout << e.what() << endl;
    }
  }

  // Деструктор - звільняє пам'ять
  ~STACK()
  {
    if (count > 0)
      delete[] stack;
  }

  // Кількість елементів у стеку
  int Count()
  {
    return count;
  }

  // Функція, яка визначає, чи пустий стек
  bool IsEmpty()
  {
    return count == 0;
  }

  // Функція, що виводить стек
  void Print()
  {
    T* p; // тимчасовий вказівник, рухається по елементах стеку
    // 1. Встановити вказівник p на вершину стеку
    p = stack;
    // 2. Вивід
    cout << "Stack: " << endl;
    if (count == 0)
      cout << "is empty." << endl;
    for (int i = 0; i < count; i++)
    {
      cout << p->street << ' ' << p->houseNumber << ' ' << p->flatNumber << endl;
      p++; // прокрутити вказівник на наступний елемент
    }
    cout << endl;
  }

};

int main() {
  STACK<Flat> st1;

  st1.push({"Stepana Bandery", 23, 10});
  st1.push({"Romana Shuhevicha", 11, 34});
  st1.push({"Stepana Bandery", 7, 12});
  st1.push({"Stepana Bandery", 21, 2});
  st1.push({"Heroiv UPA", 17, 13});

  cout << "Enter street: ";
  string userStreet;
  getline(cin, userStreet);
  cout << "Now enter number of house and flat: ";
  int numHouse, numFlat;
  cin >> numHouse >> numFlat;

  st1.push({userStreet, numHouse, numFlat});

  st1.Print();

  int countBandera = 0;
  while (!st1.IsEmpty()) {
    if (st1.pop().street == "Stepana Bandery") countBandera++;
  }

  cout << "The number of streets called \"Stepana Bandery\" is " << countBandera << '\n';

  return 0;
}