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

  MinimumAssignment minAssignmentProblem(instanceData);
  logHeader();
  logNode(data, 0, false);

  auto root = Node(minAssignmentProblem);
  tree.push(std::move(root));
  data.activeBounds.insert(root.lowerBound);

  while (not tree.empty())
  {
    auto node = tree.pop();
    data.activeBounds.erase(data.activeBounds.find(node.lowerBound));
    data.nodeCount++;

    logNode(data, tree.size(), node.feasible, node.subtours.size(), node.lowerBound);

    if (node.lowerBound > data.upperBound)
      continue;

    if (node.feasible)
    {
      if (node.lowerBound < data.upperBound)
        data.upperBound = node.lowerBound;
      continue;
    }

    auto &subtour = node.subtours[node.chosen];

    for (unsigned i = 1; i < subtour.size(); i++)
    {
      auto next = node.child(std::pair(subtour[i - 1], subtour[i]), minAssignmentProblem);

      if (next.lowerBound <= data.upperBound)
      {
        tree.push(std::move(next));
        data.activeBounds.insert(next.lowerBound);
      }
    }
  }

  logFooter();
  return data.upperBound;
}
