#include "Data.h"
#include "SearchTree.h"
#include "BranchAndBound.h"
#include <iostream>
#include <chrono>
#include <limits>
#include <tuple>
#include "Logger.h"

int main(int argc, char **argv)
{
  auto strategy = branchingStrategy(argv[2]);

  double upperBound = std::numeric_limits<double>::infinity();
  if (argc >= 4)
    upperBound = std::stod(argv[3]);

  auto data = Data(2, argv[1]);
  data.read();

  long treeSize = 0;
  auto t1 = std::chrono::steady_clock::now();

  if (strategy == BranchingStrategy::BEST_BOUND)
    std::tie(upperBound, treeSize) = branchAndBound<BestBoundTree>(data, upperBound);
  else if (strategy == BranchingStrategy::BFS)
    std::tie(upperBound, treeSize) = branchAndBound<BfsTree>(data, upperBound);
  else if (strategy == BranchingStrategy::DFS)
    std::tie(upperBound, treeSize) = branchAndBound<DfsTree>(data, upperBound);

  auto t2 = std::chrono::steady_clock::now();
  std::chrono::duration<double> d = t2 - t1;

  logSummary({
      {"Instance", data.getInstanceName()},
      {"Strategy", strategy},
      {"UB", upperBound},
      {"Tree_Size", treeSize},
      {"Total_Time", d.count()},
  });

  return 0;
}
