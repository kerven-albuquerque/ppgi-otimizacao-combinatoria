#pragma once
#include "SearchTree.h"
#include "Node.h"
#include "Data.h"
#include "BranchingTreeLog.h"

template <SearchTree Tree>
std::pair<double, long> branchAndBound(Data &instanceData, double upperBound)
{
  Tree tree;

  MinimumAssignment minAssignmentProblem(instanceData);
  BranchingTreeLog treeLog({{"IInf", 4}});

  auto root = Node(minAssignmentProblem);
  treeLog.open(root.lowerBound);
  tree.push(std::move(root));

  while (not tree.empty())
  {
    auto node = tree.pop();
    treeLog.close(node.lowerBound);

    auto logNode = [&]
    {
      Cell subtours = node.subtours.size() > 1 ? Cell(node.subtours.size()) : std::nullopt;
      treeLog.node(node.lowerBound, {subtours});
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

    auto &subtour = node.subtours[node.chosen];

    for (unsigned i = 1; i < subtour.size(); i++)
    {
      auto next = node.child(std::pair(subtour[i - 1], subtour[i]), minAssignmentProblem);

      if (next.lowerBound <= upperBound)
      {
        treeLog.open(next.lowerBound);
        tree.push(std::move(next));
      }
    }

    logNode();
  }

  treeLog.finish();
  return {upperBound, treeLog.nodes()};
}
