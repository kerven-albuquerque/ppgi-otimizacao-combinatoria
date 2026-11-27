#include "MinimumAssignment.h"

MinimumAssignment::MinimumAssignment(Data &data)
    : data(data),
      n(data.getDimension())
{
  hungarian_init(&instance, data.getMatrixCost(), n, n, HUNGARIAN_MODE_MINIMIZE_COST);
}

MinimumAssignment::~MinimumAssignment()
{
  hungarian_free(&instance);
}

std::pair<int, int **> MinimumAssignment::solve(std::vector<std::pair<int, int>> &forbiddenArcs)
{
  auto matrix = data.getMatrixCost();
  for (unsigned i = 0; i < n; i++)
    for (unsigned j = 0; j < n; j++)
      instance.cost[i][j] = matrix[i][j];
  for (auto [u, v] : forbiddenArcs)
    instance.cost[u - 1][v - 1] = FORBIDDEN;

  return {hungarian_solve(&instance), instance.assignment};
}
