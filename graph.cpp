#include <iostream>
#include <string>
#include <vector>
using namespace std;

class City {
public:
  string name;
  vector<City*> neighbours;

  City(const string& name) : name(name) {}

  void addNeighbour(City* neighbour) {
    neighbours.push_back(neighbour);
  }
};

class Road {
public:
  City* start;
  City* finish;
  double distance;

  Road(City* start, City* finish, double distance)
    : start(start), finish(finish), distance(distance) {}
};

void matrixOfIncidence(const vector<City*>& cities, const vector<Road>& roads) {
  int n = cities.size();
  int m = roads.size();
  vector<vector<bool>> matrix(n, vector<bool>(m, false));

  cout << "Roads:\t\tr1\tr2\tr3\tr4\tr5\tr6\tr7\tr8\tr9\tr10\tr11\tr12\n" << endl;
  for (int i = 0; i < n; i++) {
    cout << cities[i]->name << ":\t";
    for (int j = 0; j < m; j++) {
      if (roads[j].start == cities[i] || roads[j].finish == cities[i]) {
        matrix[i][j] = true;
      }
      cout << matrix[i][j] << "\t";
    }
    cout << endl;
  }
}

void matrixOfAdjacency(const vector<City*>& cities, const vector<Road>& roads) {
  int n = cities.size();
  vector<vector<double>> matrix(n, vector<double>(n, 0));

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (i == j) continue; // Distance to itself
      double dist = 0;
      for (const auto& road : roads) {
        if ((road.start == cities[i] && road.finish == cities[j]) ||
          (road.start == cities[j] && road.finish == cities[i])) {
          dist = road.distance;
          break;
        }
      }
      matrix[i][j] = dist;
    }
  }

  cout << "Cities:\t\tSvat. Starob. Sever. Novoayd. Alchevsk Lyhansk Rovenky Dovzhansk\n" << endl;
  for (int i = 0; i < n; i++) {
    cout << cities[i]->name << ":\t";
    for (int j = 0; j < n; j++) {
      cout << matrix[i][j] << "\t";
    }
    cout << endl;
  }
}

int main() {
  vector<City*> cities = {
      new City("Svatove"), new City("Starobilsk"), new City("Severodonetsk"), new City("Novoaydar"),
      new City("Alchevsk"), new City("Lyhansk"), new City("Rovenky"), new City("Dovzhansk")
  };

  cities[0]->addNeighbour(cities[1]);
  cities[0]->addNeighbour(cities[2]);
  cities[1]->addNeighbour(cities[0]);
  cities[1]->addNeighbour(cities[2]);
  cities[1]->addNeighbour(cities[3]);
  cities[2]->addNeighbour(cities[0]);
  cities[2]->addNeighbour(cities[1]);
  cities[2]->addNeighbour(cities[3]);
  cities[3]->addNeighbour(cities[1]);
  cities[3]->addNeighbour(cities[2]);
  cities[3]->addNeighbour(cities[5]);
  cities[4]->addNeighbour(cities[2]);
  cities[4]->addNeighbour(cities[5]);
  cities[4]->addNeighbour(cities[6]);
  cities[5]->addNeighbour(cities[3]);
  cities[5]->addNeighbour(cities[4]);
  cities[5]->addNeighbour(cities[6]);
  cities[5]->addNeighbour(cities[7]);
  cities[6]->addNeighbour(cities[4]);
  cities[6]->addNeighbour(cities[5]);
  cities[6]->addNeighbour(cities[7]);
  cities[7]->addNeighbour(cities[5]);
  cities[7]->addNeighbour(cities[6]);

  vector<Road> roads = {
      Road(cities[0], cities[1], 61), Road(cities[1], cities[3], 40), Road(cities[3], cities[5], 58),
      Road(cities[5], cities[7], 78), Road(cities[7], cities[6], 24), Road(cities[6], cities[4], 83),
      Road(cities[4], cities[2], 72), Road(cities[2], cities[0], 57), Road(cities[2], cities[1], 58),
      Road(cities[2], cities[3], 42), Road(cities[4], cities[5], 42), Road(cities[6], cities[5], 67)
  };

  cout << "Matrix of incidence: " << endl;
  matrixOfIncidence(cities, roads);
  cout << "\n\nMatrix of adjacency: " << endl;
  matrixOfAdjacency(cities, roads);

  // Freeing allocated memory
  for (auto city : cities) {
    delete city;
  }

  return 0;
}