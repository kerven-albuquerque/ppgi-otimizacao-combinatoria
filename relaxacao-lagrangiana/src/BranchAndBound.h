#pragma once
#include "SearchTree.h"
#include "Node.h"
#include "Data.h"
#include "BranchAndBoundData.h"
#include "Log.h"

template <SearchTree Tree>
double branchAndBound(Data &instanceData, double upperBound)
{
  Tree tree;
  BranchAndBoundData data(upperBound);

  LagrangianRelaxation relaxation(instanceData);
  logHeader();
  logNode(data, 0, false);

  auto root = Node(relaxation, data.upperBound);
  data.iterationCount += root.iterations;
  data.activeBounds.insert(root.lowerBound);
  tree.push(std::move(root));

  while (not tree.empty())
  {
    auto node = tree.pop();
    data.activeBounds.erase(data.activeBounds.find(node.lowerBound));
    data.nodeCount++;

    logNode(data, tree.size(), node.feasible, node.infeasibilities, node.lowerBound, node.forbiddenArcs.size());

    if (node.lowerBound > data.upperBound)
      continue;

    if (node.feasible)
    {
      if (node.lowerBound < data.upperBound)
      {
        data.upperBound = node.lowerBound;
        data.hasIncumbent = true;
      }
      continue;
    }

    for (auto e : node.chosenEdges)
    {
      auto next = node.child(e, relaxation, data.upperBound);
      data.iterationCount += next.iterations;

      if (next.lowerBound <= data.upperBound)
      {
        data.activeBounds.insert(next.lowerBound);
        tree.push(std::move(next));
      }
    }
  }

  logFooter();
  return data.upperBound;
}
