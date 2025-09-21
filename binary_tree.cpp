#include <iostream>
#include <cstdlib>
using namespace std;

struct TREE {
  char info;
  int count;
  TREE* left, * right;
};

TREE* root = NULL;
int flag = 0;
int count = 0;

// Пошук в дереві за значенням
TREE* Search(char info) {
  TREE* current = root;
  flag = 0;
  while (current != NULL && flag == 0) {
    if (info < current->info)
      current = current->left;
    else if (info > current->info)
      current = current->right;
    else
      flag = 1;
  }
  return current;
}

// Додавання елемента в дерево
void Add(TREE** current, char info) {
  if (*current != NULL) {
    if (info < (*current)->info)
      Add(&(*current)->left, info);
    else if (info > (*current)->info)
      Add(&(*current)->right, info);
    else
      (*current)->count++;
  }
  else {
    *current = new TREE;
    (*current)->info = info;
    (*current)->left = NULL;
    (*current)->right = NULL;
    (*current)->count = 1;
    ::count++;
  }
}

// Додавання елемента в дерево за допомогою циклу
void AddLoop(char info) {
  TREE* current = root;
  TREE* parent = NULL;
  while (current != NULL) {
    parent = current;
    if (info < current->info)
      current = current->left;
    else if (info > current->info)
      current = current->right;
    else {
      current->count++;
      current = NULL;
    }
  }
  if (info < parent->info) {
    current = new TREE;
    current->left = NULL;
    current->right = NULL;
    current->info = info;
    current->count = 1;
    parent->left = current;
    ::count++;
  }
  else if (info > parent->info) {
    current = new TREE;
    current->left = NULL;
    current->right = NULL;
    current->info = info;
    current->count = 1;
    parent->right = current;
    ::count++;
  }
}

// Функція для обміну значень вузла з його правим найменшим нащадком
void Changer(TREE** current, TREE** tmp) {
  if ((*current)->right != NULL)
    Changer(&(*current)->right, &(*tmp));
  else {
    (*tmp)->info = (*current)->info;
    *tmp = *current;
    *current = (*current)->left;
  }
}

// Видалення елемента з дерева
int Delete(TREE** current, char info) {
  int r = 0;
  if (*current != NULL) {
    if (info < (*current)->info)
      r = Delete(&(*current)->left, info);
    else if (info > (*current)->info)
      r = Delete(&(*current)->right, info);
    else {
      TREE* tmp = *current;
      if (tmp->right == NULL)
        *current = tmp->left;
      else if (tmp->left == NULL)
        *current = tmp->right;
      else
        Changer(&(*current)->left, &tmp);
      delete tmp;
      ::count--;
      r = 1;
    }
  }
  return r;
}

// Виведення дерева у зворотньому симетричному порядку
void ShowBackSymmetric(TREE* current, int l) {
  if (current != NULL) {
    ShowBackSymmetric(current->right, l + 1);
    for (int i = 0; i < l; i++)
      cout << "\t";
    cout << current->info << endl;
    ShowBackSymmetric(current->left, l + 1);
  }
}

// Виведення дерева з підрахунком кількості повторюваних значень
void Show(TREE* current) {
  if (current != NULL) {
    Show(current->left);
    cout << current->info << '(' << current->count << ')' << ' ';
    Show(current->right);
  }
}

// Очищення пам'яті від усіх елементів дерева
void Clear(TREE** current) {
  if (*current != NULL) {
    Clear(&(*current)->left);
    Clear(&(*current)->right);
    delete* current;
    ::count--;
    if (::count == 0)
      *current = NULL;
  }
}

// Головна функція
int main() {

  Add(&root, 'I');
  Add(&root, 'T');
  Add(&root, 'E');
  Add(&root, 'C');
  Add(&root, 'O');
  Add(&root, 'W');
  Add(&root, 'D');
  Add(&root, 'R');
  Add(&root, 'U');

  if (Search('O')) {
    cout << "Element \"OF\" was found.\n";
    ShowBackSymmetric(root, 0);
    cout << "\nNow we will delete it.\n";
    Delete(&root, 'O');
    cout << "Element has been already deleted.\n";
    ShowBackSymmetric(root, 0);
  }
  else {
    cout << "Element \"OF\" wasn't found.\n";
    ShowBackSymmetric(root, 0);
    cout << "\nNow we will add it.\n";
    Add(&root, 'O');
    cout << "Element has been already added.\n";
    ShowBackSymmetric(root, 0);
  }

  Clear(&root);
  cout << "\nThe tree is cleared.\n";

  return 0;
}