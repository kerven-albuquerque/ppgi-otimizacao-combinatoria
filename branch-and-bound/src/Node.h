#pragma once
#include "MinimumAssignment.h"
#include <vector>

class Node
{
  void update(MinimumAssignment &p);
  void updateSubtours(int **assignment, int n);
  void updateChosen();
  void updateFeasible();

public:
  std::vector<std::pair<int, int>> forbiddenArcs;
  std::vector<std::vector<int>> subtours;
  double lowerBound;
  int chosen;
  bool feasible;

  Node() = default;
  Node(MinimumAssignment &p);
  Node child(std::pair<int, int> newForbiddenArc, MinimumAssignment &p);
};
