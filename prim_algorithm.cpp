#include <iostream>
#include <vector>
#include <limits>

using namespace std;

class Graph {
private:
  int V;
  vector<vector<int>> adj;

  int minKey(const vector<int>& key, const vector<bool>& mstSet) {
    int min = INT_MAX, min_index = -1;

    for (int v = 0; v < V; ++v) {
      if (!mstSet[v] && key[v] < min) {
        min = key[v];
        min_index = v;
      }
    }

    return min_index;
  }

public:
  Graph(int vertices) : V(vertices) {
    adj.resize(V, vector<int>(V, 0));
  }

  void addEdge(int u, int v, int value) {
    adj[u - 1][v - 1] = value;
    adj[v - 1][u - 1] = value;
  }

  void printGraph() {
    cout << '\t';
    for (int i = 0; i < V; ++i)
      cout << i + 1 << '\t';
    cout << '\n';

    for (int i = 0; i < V; ++i) {
      cout << i + 1 << '\t';
      for (int j = 0; j < V; ++j) {
        cout << adj[i][j] << '\t';
      }
      cout << endl;
    }
  }

  int countWeight() {
    int result = 0;
    for (int i = 0; i < V; ++i)
      for (int j = i + 1; j < V; ++j)
        result += adj[i][j];
    return result;
  }

  Graph primMST() {
    vector<int> key(V, INT_MAX); // ключі для ваги ребер
    vector<int> parent(V, -1);    // батьківські вершини
    vector<bool> mstSet(V, false); // визначає, чи вже включена вершина в МКД

    // Починаємо з першої вершини
    key[0] = 0;
    parent[0] = -1;

    // Побудова МКД
    for (int count = 0; count < V - 1; ++count) {
      // Вибір вершини з найменшим ключем, яка ще не включена в МКД
      int u = minKey(key, mstSet);

      // Додаємо вибрану вершину в МКД
      mstSet[u] = true;

      // Оновлення ключів сусідніх вершин, які ще не включені в МКД
      for (int v = 0; v < V; ++v) {
        if (adj[u][v] && !mstSet[v] && adj[u][v] < key[v]) {
          parent[v] = u;
          key[v] = adj[u][v];
        }
      }
    }

    // Побудова МКД у вигляді графа
    Graph mstGraph(V);
    for (int i = 1; i < V; ++i) {
      mstGraph.addEdge(i + 1, parent[i] + 1, adj[i][parent[i]]);
    }

    return mstGraph;
  }

};

int main() {
  Graph g(6);
  g.addEdge(1, 2, 6);
  g.addEdge(1, 3, 1);
  g.addEdge(1, 4, 5);
  g.addEdge(2, 3, 5);
  g.addEdge(3, 4, 5);
  g.addEdge(2, 5, 3);
  g.addEdge(3, 5, 6);
  g.addEdge(5, 6, 6);
  g.addEdge(3, 6, 4);
  g.addEdge(4, 6, 2);

  Graph mstGraph = g.primMST();

  cout << "Матриця суміжності мінімального каркасного дерева: \n";
  mstGraph.printGraph();
  cout << "\nЙого вага дорівнює " << mstGraph.countWeight() << ".\n";

  return 0;
}