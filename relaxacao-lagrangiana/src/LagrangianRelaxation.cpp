#include "LagrangianRelaxation.h"

LagrangianRelaxation::LagrangianRelaxation(Data &data)
    : data(data),
      n(data.getDimension()),
      distMatrixWithoutZero(data.getDimension() - 1, std::vector<double>(data.getDimension() - 1))
{
  auto matrix = data.getMatrixCost();
  for (unsigned i = 1; i < n; i++)
    for (unsigned j = 1; j < n; j++)
      distMatrixWithoutZero[i - 1][j - 1] = (matrix[i][j] == INFINITE ? FORBIDDEN : matrix[i][j]);
}

std::pair<double, std::vector<std::pair<int, int>>> LagrangianRelaxation::solve(std::vector<std::pair<int, int>> const &forbiddenArcs, std::vector<double> const &lambda)
{
  std::vector<bool> forbiddenFromZero(n, false);

  for (unsigned i = 1; i < n; i++)
    for (unsigned j = 1; j < n; j++)
      distMatrixWithoutZero[i - 1][j - 1] += lambda[i] + lambda[j];

  for (auto [u, v] : forbiddenArcs)
  {
    if (u != 0 and v != 0)
    {
      distMatrixWithoutZero[u - 1][v - 1] = FORBIDDEN;
      distMatrixWithoutZero[v - 1][u - 1] = FORBIDDEN;
    }
    else
    {
      forbiddenFromZero[u] = true;
      forbiddenFromZero[v] = true;
    }
  }

  auto kruskal = Kruskal(distMatrixWithoutZero);
  auto value = kruskal.MST(n - 1);
  auto edges = kruskal.getEdges();

  auto matrix = data.getMatrixCost();
  for (unsigned i = 1; i < n; i++)
    for (unsigned j = 1; j < n; j++)
      distMatrixWithoutZero[i - 1][j - 1] = (matrix[i][j] == INFINITE ? FORBIDDEN : matrix[i][j]);

  size_t firstNearest = n;
  double firstNearestDist = FORBIDDEN;
  size_t secondNearest = n;
  double secondNearestDist = FORBIDDEN;

  for (unsigned j = 1; j < n; j++)
  {
    if (forbiddenFromZero[j])
      continue;

    auto dist = matrix[0][j] + lambda[0] + lambda[j];

    if (dist < firstNearestDist)
    {
      secondNearest = firstNearest;
      secondNearestDist = firstNearestDist;
      firstNearest = j;
      firstNearestDist = dist;
    }
    else if (dist < secondNearestDist)
    {
      secondNearest = j;
      secondNearestDist = dist;
    }
  }

  if (secondNearest == n)
    return {1e18, {}};

  value += firstNearestDist + secondNearestDist;
  for (auto &[u, v] : edges)
  {
    ++u;
    ++v;
  }
  edges.emplace_back(0, firstNearest);
  edges.emplace_back(0, secondNearest);

  return {value, edges};
}

SubgradientData LagrangianRelaxation::subgradient(std::vector<std::pair<int, int>> const &forbiddenArcs, double upperBound, std::vector<double> &lambda)
{
  double epsilon = 1;
  int k = 0;
  int iterations = 0;

  SubgradientData best;
  best.value = -1e10;

  while (epsilon > EPS_MIN)
  {
    auto [value, edges] = solve(forbiddenArcs, lambda);
    iterations++;
    if (value > best.value)
    {
      best = {value, edges, lambda};
      k = 0;
    }
    else
    {
      k++;
      if (k >= K_MAX)
      {
        k = 0;
        epsilon /= 2;
      }
    }

    std::vector<int> degree(n, 0);
    for (auto [u, v] : edges)
    {
      degree[u]++;
      degree[v]++;
    }

    double sum = 0;
    for (auto d : degree)
      sum += (2 - d) * (2 - d);

    if (sum == 0)
    {
      best = {value, edges, lambda};
      break;
    }

    double mu = epsilon * (upperBound - value) / sum;
    for (auto i = 0; i < n; i++)
      lambda[i] += mu * (degree[i] - 2);
  }

  best.iterations = iterations;
  return best;
}