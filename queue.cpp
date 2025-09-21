#include <iostream>
#include <new>

using namespace std;

// Динамічна структура даних типу "черга"
template <typename T>
class Queue
{
private:
  T* p; // динамічний масив
  int count; // к-сть елементів у черзі

public:
  // конструктор за замовчуванням
  Queue()
  {
    count = 0; // черга пуста
  }

  // конструктор копіювання 
  Queue(const Queue& obj)
  {
    // скопіювати obj в поточний об'єкт
    count = obj.count;

    try {
      // спроба виділити заново пам'ять для p
      p = new T[count];
      // заповнити значеннями
      for (int i = 0; i < count; i++)
        p[i] = obj.p[i];
    }
    catch (bad_alloc e)
    {
      // якщо пам'ять не виділена, то вивести текст помилки
      cout << e.what() << endl;
      count = 0; // створити пусту чергу
    }
  }

  // додати елемент в чергу
  void push(T item)
  {
    T* p2; // оголосити додатковий покажчик
    p2 = p; // перенаправити додатковий покажчик на p

    try {
      // спроба виділити новий фрагмент пам'яті для p, але на 1 більше
      p = new T[count + 1];

      // скопіювати дані з ділянки на яку вказує p2 (старі дані)
      // в ділянку, на яку вказує p
      for (int i = 0; i < count; i++)
        p[i] = p2[i];

      // скопіювати останній елемент
      p[count] = item;

      // збільшити к-сть елементів на 1
      count++;

      // звільнити попередньо виділену пам'ять
      if (count > 1)
        delete[] p2;
    }
    catch (bad_alloc e)
    {
      // якщо пам'ять не виділена
      cout << e.what() << endl; // вивести повідомлення про помилку

      // повернути старий покажчик на p
      p = p2;
    }
  }

  // витягнути перший елемент з черги
  T pop()
  {
    if (count == 0) // черга пуста
      return 0;

    // запам'ятати елемент, що витягується з черги
    T item;
    item = p[0];

    // сформувати нову ділянку пам'яті, яка на 1 менше
    try {
      T* p2;

      // спроба виділити пам'ять
      p2 = new T[count - 1];

      count--; // зменшити к-сть елементів у черзі

      // p=>p2
      for (int i = 0; i < count; i++)
        p2[i] = p[i + 1]; // копіюються усі крім першого елементу

      // звільнити ділянку, на яку вказує p
      if (count > 0)
        delete[] p;

      // перенаправити p на p2
      p = p2;

      // повернути витягнутий з черги елемент item
      return item;
    }
    catch (bad_alloc e)
    {
      // якщо пам'ять не виділилась, то повернути 0
      cout << e.what() << endl;
      return 0;
    }
  }

  // операторна функція operator=(), 
  // реалізує присвоювання об'єктів типу Queue
  Queue& operator=(const Queue& obj)
  {
    T* p2; // покажчик на додаткову пам'ять

    try {
      // спроба виділити нову ділянку пам'яті для p2
      p2 = new T[obj.count];

      // якщо пам'ять виділена успішно, 
      // можна звільняти попередньо виділену пам'ять для p
      if (count > 0)
        delete[] p;

      // скопіювати obj в поточний об'єкт
      p = p2; // перенаправити p на p2
      count = obj.count;

      // заповнити значеннями
      for (int i = 0; i < count; i++)
        p[i] = obj.p[i];
    }
    catch (bad_alloc e)
    {
      // якщо пам'ять не виділилась, то вивести відповідне повідомлення
      cout << e.what() << endl;
    }
    return *this; // повернути поточний об'єкт
  }

  // деструктор
  ~Queue()
  {
    if (count > 0)
      delete[] p;
  }

  // прочитати перший елемент з черги не витягуючи його
  T GetItem()
  {
    if (count > 0)
      return p[0];
    else
      return 0;
  }

  // очищення черги
  void clear()
  {
    if (count > 0)
    {
      delete[] p;
      count = 0;
    }
  }

  // перевірка існування елементів у черзі
  bool IsEmpty() const {
    return count == 0;
  }

  // кількість елементів у черзі
  int GetN()
  {
    return count;
  }

  // метод, що виводить чергу
  void print(const char* objName)
  {
    cout << "Object: " << objName << endl;
    for (int i = 0; i < count; i++)
      cout << p[i] << "\t";
    cout << endl;
    cout << "---------------------" << endl;
  }
};


double calculateAverage(Queue<int>& obj) {

  if (obj.IsEmpty()) {
    cout << "Queue is empty. Cannot calculate average.\n";
    return 0.0;
  }

  Queue<int> queue(obj);

  int count = queue.GetN();

  double sum = 0.0;
  while (!queue.IsEmpty()) {
    sum += queue.pop();
  }

  return sum / count;
}

int main() {
  
  Queue<int> queue;

  queue.push(1);
  queue.push(2);
  queue.push(2);

  cout << "The average of all items in the queue is " << calculateAverage(queue) << '\n';
  
  return 0;
}