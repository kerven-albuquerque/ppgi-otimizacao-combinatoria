#pragma once
#include "Data.h"
#include "Kruskal.h"
#include <vector>

constexpr double FORBIDDEN = 1e18;
constexpr double EPS_MIN = 1e-5;
constexpr double K_MAX = 30;

struct SubgradientData
{
  double value;
  std::vector<std::pair<int, int>> edges;
  std::vector<double> lambda;
  int iterations;
};

class LagrangianRelaxation
{
  Data &data;
  std::vector<std::vector<double>> distMatrixWithoutZero;

  std::pair<double, std::vector<std::pair<int, int>>> solve(std::vector<std::pair<int, int>> const &forbiddenArcs, std::vector<double> const &lambda);

public:
  size_t const n;

  LagrangianRelaxation(Data &data);

  LagrangianRelaxation(LagrangianRelaxation const &) = delete;
  LagrangianRelaxation &operator=(LagrangianRelaxation const &) = delete;

  SubgradientData subgradient(std::vector<std::pair<int, int>> const &forbiddenArcs, double upperBound, std::vector<double> &lambda);
};
