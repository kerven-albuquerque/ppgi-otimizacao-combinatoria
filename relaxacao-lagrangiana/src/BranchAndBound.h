#pragma once
#include "SearchTree.h"
#include "Node.h"
#include "Data.h"
#include "BranchingTreeLog.h"

template <SearchTree Tree>
std::pair<double, long> branchAndBound(Data &instanceData, double upperBound)
{
  Tree tree;
  unsigned iterationCount = 0;

  LagrangianRelaxation relaxation(instanceData);
  BranchingTreeLog treeLog({{"IInf", 4}, {"ItCnt", 9}, {"Depth", 5}});

  auto root = Node(relaxation, upperBound);
  iterationCount += root.iterations;
  treeLog.open(root.lowerBound);
  tree.push(std::move(root));

  while (not tree.empty())
  {
    auto node = tree.pop();
    treeLog.close(node.lowerBound);

    auto logNode = [&]
    {
      Cell infeasibilities = node.infeasibilities > 0 ? Cell(node.infeasibilities) : std::nullopt;
      treeLog.node(node.lowerBound, {infeasibilities, iterationCount, node.forbiddenArcs.size()});
    };

    if (node.lowerBound > upperBound)
    {
      logNode();
      continue;
    }

    if (node.feasible)
    {
      if (node.lowerBound < upperBound)
      {
        upperBound = node.lowerBound;
        treeLog.incumbent(upperBound);
      }
      logNode();
      continue;
    }

    for (auto e : node.chosenEdges)
    {
      auto next = node.child(e, relaxation, upperBound);
      iterationCount += next.iterations;

      if (next.lowerBound <= upperBound)
      {
        treeLog.open(next.lowerBound);
        tree.push(std::move(next));
      }
    }

    logNode();
  }

  treeLog.finish({std::nullopt, iterationCount, std::nullopt});
  return {upperBound, treeLog.nodes()};
}
