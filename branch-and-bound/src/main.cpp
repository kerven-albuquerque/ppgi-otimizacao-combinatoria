#include "Data.h"
#include "SearchTree.h"
#include "BranchAndBound.h"
#include <iostream>
#include <chrono>
#include <limits>

int main(int argc, char **argv)
{
  auto strategy = branchingStrategy(argv[2]);

  double upperBound = std::numeric_limits<double>::infinity();
  if (argc >= 4)
    upperBound = std::stod(argv[3]);

  auto data = Data(2, argv[1]);
  data.read();

  auto t1 = std::chrono::steady_clock::now();

  if (strategy == BranchingStrategy::BEST_BOUND)
    upperBound = branchAndBound<BestBoundTree>(data, upperBound);
  else if (strategy == BranchingStrategy::BFS)
    upperBound = branchAndBound<BfsTree>(data, upperBound);
  else if (strategy == BranchingStrategy::DFS)
    upperBound = branchAndBound<DfsTree>(data, upperBound);

  auto t2 = std::chrono::steady_clock::now();
  auto d = std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1);

  std::cout << data.getInstanceName() << ","
            << strategy << ","
            << upperBound << ","
            << d.count() << std::endl;

  return 0;
}
