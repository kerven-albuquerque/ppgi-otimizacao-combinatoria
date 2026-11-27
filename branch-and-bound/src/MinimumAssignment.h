#pragma once
#include "hungarian.h"
#include "Data.h"
#include <vector>

constexpr double FORBIDDEN = 99999999;

class MinimumAssignment
{
  Data &data;
  hungarian_problem_t instance;

public:
  size_t const n;

  MinimumAssignment(Data &data);
  ~MinimumAssignment();

  MinimumAssignment(MinimumAssignment const &) = delete;
  MinimumAssignment &operator=(MinimumAssignment const &) = delete;

  std::pair<int, int **> solve(std::vector<std::pair<int, int>> &forbiddenArcs);
};
