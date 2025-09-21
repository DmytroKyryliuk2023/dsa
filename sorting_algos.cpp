#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void countingSort() {
  vector<int> array = { 4, 2, 2, 8, 3, 3, 1 };

  cout << "\nПочатковий масив: ";
  for (int element : array) {
    cout << element << " ";
  }
  cout << '\n';

  // 1. Finding the maximum value
  int max_val = *max_element(array.begin(), array.end());

  // 2. Creating a temporary array for counting
  vector<int> count(max_val + 1, 0);

  // 3. Counting the occurrences of each element
  for (int element : array) {
    count[element]++;
  }

  // 4. Rewriting the original array according to the count
  int index = 0;
  for (int i = 0; i <= max_val; ++i) {
    while (count[i] > 0) {
      array[index++] = i;
      count[i]--;
    }
  }

  cout << "Вихідний масив: ";
  for (int element : array) {
    cout << element << " ";
  }
  cout << '\n';
}

void binaryInsertionSort() {
  vector<int> arr = { 1, 2, 3, 5, 6 };

  cout << "\nПочатковий масив: ";
  for (int element : arr) {
    cout << element << " ";
  }
  cout << '\n';

  int key = 4;
  int left = 0;
  int right = arr.size() - 1;

  // Бінарний пошук місця для вставки елемента key
  while (left <= right) {
    int mid = left + (right - left) / 2;
    if (arr[mid] > key)
      right = mid - 1;
    else
      left = mid + 1;
  }

  // Вставка елемента в знайдене місце
  arr.insert(arr.begin() + left, key);

  cout << "Вихідний масив: ";
  for (int element : arr) {
    cout << element << " ";
  }
  cout << '\n';
}

void insertionSort() {
  vector<int> arr = { 12, 11, 13, 5, 6 };

  cout << "\nПочатковий масив: ";
  for (int element : arr) {
    cout << element << " ";
  }
  cout << '\n';

  int n = arr.size();
  for (int i = 1; i < n; ++i) {
    int key = arr[i];
    int j = i - 1;

    // Переміщення елементів, більших за key, на одну позицію вправо
    while (j >= 0 && arr[j] > key) {
      arr[j + 1] = arr[j];
      j = j - 1;
    }
    arr[j + 1] = key;
  }

  cout << "Вихідний масив: ";
  for (int element : arr) {
    cout << element << " ";
  }
  cout << '\n';
}

//-------------------------------
// Функція для розділення масиву та повернення індексу опорного елемента
int partition(vector<int>& arr, int low, int high) {
  int pivot = arr[high]; // Опорний елемент
  int i = low - 1; // Індекс меншого елементу

  for (int j = low; j <= high - 1; j++) {
    // Якщо поточний елемент менший або рівний опорному
    if (arr[j] <= pivot) {
      i++; // Збільшуємо індекс меншого елементу
      swap(arr[i], arr[j]); // Обмін значень
    }
  }
  swap(arr[i + 1], arr[high]); // Поміщаємо опорний елемент на його правильне місце
  return i + 1; // Повертаємо індекс опорного елемента
}

// Функція рекурсивного швидкого сортування
void quickSort(vector<int>& arr, int low, int high) {
  if (low < high) {
    // pivot - індекс опорного елемента
    int pivot = partition(arr, low, high);

    // Рекурсивно сортуємо елементи перед та після опорного елемента
    quickSort(arr, low, pivot - 1);
    quickSort(arr, pivot + 1, high);
  }
}

void QuickSort() {
  vector<int> arr = { 10, 7, 8, 9, 1, 5 };
  int n = arr.size();

  cout << "Початковий масив: ";
  for (int element : arr) {
    cout << element << " ";
  }
  cout << endl;

  quickSort(arr, 0, n - 1);

  cout << "Відсортований масив: ";
  for (int element : arr) {
    cout << element << " ";
  }
  cout << endl;
}

//-------------------------------

int main() {
  
  cout << "Введіть номер для вибору сортування: \n";
  cout << "  1 - сортування підрахунком, \n  2 - сортування бінарним включенням,\n  3 - сортування вставками,\n  4 - швидке сортування.\n\n";

  int n;
  cin >> n;

  switch (n) {
  case 1:
    countingSort();
    break;
  case 2:
    binaryInsertionSort();
    break;
  case 3:
    insertionSort();
    break;
  case 4:
    QuickSort();
    break;
  default:
    cout << "Неправильний номер.\n\n";
    return -1;
  }

  return 0;
}