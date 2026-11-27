#pragma once
#include "LagrangianRelaxation.h"
#include <vector>

class Node
{
  void update(LagrangianRelaxation &p, double upperBound);

public:
  std::vector<std::pair<int, int>> forbiddenArcs;
  std::vector<std::pair<int, int>> chosenEdges;
  std::vector<double> lambda;
  int maxDegree;
  int infeasibilities;
  int iterations;
  double lowerBound;
  bool feasible;

  Node() = default;
  Node(LagrangianRelaxation &p, double upperBound);
  Node child(std::pair<int, int> newForbiddenArc, LagrangianRelaxation &p, double upperBound);
};
