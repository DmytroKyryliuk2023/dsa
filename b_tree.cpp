#include <iostream>
//#include <windows.h>

using namespace std;

const int ORDER = 6; // порядок Б-дерева

struct Node {
  int keys[ORDER - 1]; // масив ключів вузла
  Node* children[ORDER]; // масив вказівників на дочірні вузли
  int num_keys; // кількість ключі у вузлі
  bool leaf; // чи є вузол листком

  Node(bool leaf = true) : num_keys(0), leaf(leaf) {
    for (int i = 0; i < ORDER; ++i) {
      children[i] = nullptr;
    }
  }
};

class BTree {
private:
  Node* root;

  // вставка ключа у вузол, який не є заповненим
  void insertNonFull(Node* node, int key) {
    int i = node->num_keys - 1; // індекс останнього ключа у вузлі
    if (node->leaf) {
      while (i >= 0 && key < node->keys[i]) { // пошук місця для вставки ключа у впорядкований масив
        node->keys[i + 1] = node->keys[i]; // зсув ключів, щоб зробити місце для нового ключа
        i--;
      }
      node->keys[i + 1] = key; // вставка ключа
      node->num_keys++;
    }
    else {
      while (i >= 0 && key < node->keys[i]) { // пошук дочірнього вузла для вставки ключа
        i--;
      }
      i++;
      if (node->children[i]->num_keys == ORDER - 1) { // якщо дочірній вузол переповнений
        splitChild(node, i, node->children[i]); // розділення переповненого вузла
        if (key > node->keys[i]) {
          i++;
        }
      }
      insertNonFull(node->children[i], key); // рекурсивна вставка ключа у дочірній вузол
    }
  }

  // розділення дочірнього вузла при переповненні
  void splitChild(Node* parent, int index, Node* child) {
    Node* new_child = new Node(child->leaf); // створення нового дочірнього вузла
    new_child->num_keys = ORDER / 2 - 1; // встановлення кількості ключів у новому вузлі
    for (int i = 0; i < ORDER / 2 - 1; ++i) { // копіювання верхньої половини ключів у новий вузол
      new_child->keys[i] = child->keys[i + ORDER / 2];
    }
    if (!child->leaf) { // якщо дочірній вузол не є листком
      for (int i = 0; i < ORDER / 2; ++i) { // копіювання вказівників на дочірні вузли
        new_child->children[i] = child->children[i + ORDER / 2];
      }
    }
    child->num_keys = ORDER / 2 - 1; // зміна кількості ключів у вихідному дочірньому вузлі
    for (int i = parent->num_keys; i > index; --i) { // зсув вказівників у батьківському вузлі
      parent->children[i + 1] = parent->children[i];
    }
    parent->children[index + 1] = new_child; // вставка нового дочірнього вузла у батьківський вузол
    for (int i = parent->num_keys - 1; i >= index; --i) {
      parent->keys[i + 1] = parent->keys[i];
    }
    parent->keys[index] = child->keys[ORDER / 2 - 1]; // вставка ключа у батьківський вузол
    parent->num_keys++;
  }

  // пошук ключа у вузлі
  Node* search(Node* node, int key) {
    int i = 0;
    while (i < node->num_keys && key > node->keys[i]) { // прохід через ключі вузла
      i++;
    }
    if (i < node->num_keys && key == node->keys[i]) { // якщо ключ знайдено в поточному вузлі
      return node; // повернення посилання на поточний вузол
    }
    if (node->leaf) {
      return nullptr;
    }
    return search(node->children[i], key); // рекурсивний виклик для дочірнього вузла, який містить ключ
  }

  // пошук вузла з мінімальним ключем
  Node* findMinKeyNode(Node* node) {
    while (!node->leaf) {
      node = node->children[0];
    }
    return node;
  }

  // видалення ключа з вузла
  void remove(Node* node, int key) {
    int idx = 0;
    while (idx < node->num_keys && key > node->keys[idx]) { // пошук індексу ключа у вузлі
      idx++;
    }

    if (idx < node->num_keys && node->keys[idx] == key) { // якщо ключ знайдено у вузлі
                  // видалення ключа з листка
      if (node->leaf) {
        for (int i = idx; i < node->num_keys - 1; ++i) { // пересування ключів вліво, щоб видалити ключ
          node->keys[i] = node->keys[i + 1];
        }
        node->num_keys--;
      }
      else {
        // обробка видалення ключа з нелисткового вузла
        Node* pred = node->children[idx]; // попередній вузол
        Node* succ = node->children[idx + 1]; // наступний вузол

        if (pred->num_keys >= ORDER / 2) { // якщо попередній вузол має досить ключів
          int predKey = getPredecessor(pred); // отримання попередника
          node->keys[idx] = predKey; // замінити видаляємий ключ на попередника
          remove(pred, predKey);
        }
        else if (succ->num_keys >= ORDER / 2) {
          int succKey = getSuccessor(succ);
          node->keys[idx] = succKey;
          remove(succ, succKey);
        }
        else {
          mergeNodes(node, idx);
          remove(pred, key);
        }
      }
    }
    else { // якщо ключ не знайдено у вузлі
        // рекурсивний виклик для вузла-нащадка що містить ключ
      if (node->leaf) {
        cout << "Ключ " << key << " не знайдено." << endl;
        return;
      }

      bool isLastChild = (idx == node->num_keys); // перевірка чи є поточний вузол останнім дочірнім вузлом
      Node* child = node->children[idx]; // вибір наступного дочірнього вузла
      if (child->num_keys == ORDER / 2 - 1) { // якщо дочірній вузол має недостатньо ключів
        if (idx > 0 && node->children[idx - 1]->num_keys >= ORDER / 2) {  // якщо попередній дочірній вузол має досить ключів
          borrowFromPrev(node, idx); // позичення ключа від попереднього вузла
        }
        else if (idx < node->num_keys && node->children[idx + 1]->num_keys >= ORDER / 2) { // якщо наступний дочірній вузол має досить ключів
          borrowFromNext(node, idx); // позичення ключа від наступного вузла
        }
        else if (idx < node->num_keys) { // якщо є наступний дочірній вузол
          mergeNodes(node, idx);
        }
        else { // якщо поточний вузол останній
          mergeNodes(node, idx - 1); // об'єднання з попереднім вузлом
        }
      }
      remove(child, key);
    }
  }

  // отримання наступника ключа
  int getPredecessor(Node* node) {
    while (!node->leaf) {
      node = node->children[node->num_keys]; // перехід до останнього дочірнього вузла
    }
    return node->keys[node->num_keys - 1];
  }

  // отримання попередника ключа
  int getSuccessor(Node* node) {
    while (!node->leaf) {
      node = node->children[0]; // перехід до першого дочірнього вузла
    }
    return node->keys[0];
  }

  // взяття позики від попереднього вузла
  void borrowFromPrev(Node* node, int idx) {
    Node* child = node->children[idx]; // дочірній вузол, який потрібно позичити
    Node* sibling = node->children[idx - 1]; // попередній вузол

    for (int i = child->num_keys; i > 0; --i) { // зсув ключів у дочірньому вузлі
      child->keys[i] = child->keys[i - 1];
    }

    if (!child->leaf) {
      for (int i = child->num_keys + 1; i > 0; --i) { // зсув вказівників на дочірні вузли
        child->children[i] = child->children[i - 1];
      }
    }

    child->keys[0] = node->keys[idx - 1]; // встановлення ключа з батьківського вузла у дочірній вузол

    if (!child->leaf) {
      child->children[0] = sibling->children[sibling->num_keys]; // переміщення останнього дочірнього вузла попереднього вузла до дочірнього вузла
    }

    node->keys[idx - 1] = sibling->keys[sibling->num_keys - 1]; // переміщення ключа з попереднього вузла до батьківського вузла

    child->num_keys++; // збільшення кількості ключів у дочірньому вузлі
    sibling->num_keys--; // зменшення кількості ключів у попередньому вузлі
  }

  // взяття позики від наступного вузла
  void borrowFromNext(Node* node, int idx) {
    Node* child = node->children[idx];
    Node* sibling = node->children[idx + 1];

    child->keys[child->num_keys] = node->keys[idx];

    if (!child->leaf) {
      child->children[child->num_keys + 1] = sibling->children[0];
    }

    node->keys[idx] = sibling->keys[0];

    for (int i = 1; i < sibling->num_keys; ++i) {
      sibling->keys[i - 1] = sibling->keys[i];
    }

    if (!sibling->leaf) {
      for (int i = 1; i <= sibling->num_keys; ++i) {
        sibling->children[i - 1] = sibling->children[i];
      }
    }

    child->num_keys++;
    sibling->num_keys--;
  }

  // об'єднання вузлів
  void mergeNodes(Node* node, int idx) {
    Node* child = node->children[idx]; // дочірній вузол
    Node* sibling = node->children[idx + 1]; // сусідній вузол

    child->keys[ORDER / 2 - 1] = node->keys[idx]; // перенесення ключа з батьківського вузла до дочірнього вузла

    for (int i = 0; i < sibling->num_keys; ++i) { // копіювання ключів з сусіднього вузла до дочірнього вузла
      child->keys[i + ORDER / 2] = sibling->keys[i];
    }

    if (!child->leaf) {
      for (int i = 0; i <= sibling->num_keys; ++i) { // переміщення вказівників на дочірні вузли
        child->children[i + ORDER / 2] = sibling->children[i];
      }
    }

    for (int i = idx + 1; i < node->num_keys; ++i) { // зсув ключів у батьківському вузлі
      node->keys[i - 1] = node->keys[i];
    }

    for (int i = idx + 2; i <= node->num_keys; ++i) { // зсув вказівників на дочірні вузли у батьківському вузлі
      node->children[i - 1] = node->children[i];
    }

    child->num_keys += sibling->num_keys + 1; // оновлення кількості ключів у дочірньому вузлі
    node->num_keys--; // зменшення кількості ключів у батьківському вузлі

    delete sibling; // видалення сусіднього вузла
  }


public:
  // констурктор
  BTree() : root(nullptr) {}

  // вставка ключа у Б-дерево
  void insert(int key) {
    if (!root) {
      root = new Node(true);
      root->keys[0] = key; // додавання ключа до кореневого вузла
      root->num_keys = 1;
    }
    else {
      if (root->num_keys == ORDER - 1) { // якщо кореневий вузол заповнений
        Node* new_root = new Node(false);
        new_root->children[0] = root; // встановлення дочірнього вузла в старий кореневий вузол
        splitChild(new_root, 0, root);
        int i = (key > new_root->keys[0]) ? 1 : 0; // визначення позиції для вставки ключа
        insertNonFull(new_root->children[i], key); // вставка ключа в піддерево
        root = new_root;
      }
      else {
        insertNonFull(root, key);
      }
    }
  }

  // видалення ключа
  void remove(int key) {
    if (!root) {
      cout << "Дерево пусте." << endl;
      return;
    }
    remove(root, key);
    if (root->num_keys == 0) {
      Node* temp = root; // тимчасовий вузол для збереження кореневого вузла
      if (root->leaf) {
        root = nullptr;
      }
      else {
        root = root->children[0];
      }
      delete temp;
    }
  }

  // обхід вузлів впорядковано
   void inorderTraversal(Node* node) {
    if (node) {
      for (int i = 0; i < node->num_keys; ++i) {
        if (!node->leaf) {
          inorderTraversal(node->children[i]); // рекурсивний виклик для дочірнього вузла
        }
        cout << node->keys[i] << " ";
      }
      if (!node->leaf) {
        inorderTraversal(node->children[node->num_keys]);
      }
    }
  }

  // виведення Б-дерева
  void print() {
    if (root) {
      inorderTraversal(root);
      cout << endl;
    }
    else {
      cout << "Б-дерево пусте." << endl;
    }
  }
};

int main() {

  BTree btree;

  int elements[] = { 4, 15, 25, 200, 36, 98, 5, 29, 45, 17, 10, 8 };
  for (int element : elements) {
    btree.insert(element);
  }

  cout << "Початкове Б-дерево:" << endl;
  btree.print(); cout << endl << endl;

  int elements_to_remove[] = { 8, 130, 13, 34 };
  for (int element : elements_to_remove) {
    btree.remove(element);
  }

  cout << endl << "Б-дерево після видалення 8, 130, 13, 34:" << endl;
  btree.print();

  return 0;
}