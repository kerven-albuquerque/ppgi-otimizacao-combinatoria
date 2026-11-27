#pragma once
#include <set>
#include <chrono>

struct BranchAndBoundData
{
  unsigned nodeCount = 0;
  unsigned long iterationCount = 0;
  double upperBound;
  bool hasIncumbent = false;
  std::multiset<double> activeBounds;

  std::chrono::steady_clock::time_point const startTime = std::chrono::steady_clock::now();
  std::chrono::steady_clock::time_point lastPrintTime = startTime - std::chrono::hours(1);

  BranchAndBoundData(double upperBound) : upperBound(upperBound) {}
};
