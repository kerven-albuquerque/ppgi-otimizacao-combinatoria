#ifndef KRUSKAL_H
#define KRUSKAL_H

#include <cstdio>
#include <iostream>
#include <vector>
#include <queue>
#include <utility>

typedef std::pair<int, int> ii;
typedef std::vector<std::vector<double>> vvi;
typedef std::vector<ii> vii;

class Kruskal
{
public:
  Kruskal(vvi dist);

  double MST(int nodes);
  vii getEdges();

private:
  std::priority_queue<std::pair<double, ii>> graph;
  std::vector<int> pset;
  vii edges;

  void initDisjoint(int n);
  int findSet(int i);
  void unionSet(int i, int j);
  bool isSameSet(int i, int j);
};

#endif
