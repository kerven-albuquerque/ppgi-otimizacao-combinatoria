#include "SearchTree.h"

bool BestBoundTree::compareNodes(Node const &a, Node const &b)
{
  return a.lowerBound > b.lowerBound;
}

void BestBoundTree::push(Node &&node)
{
  tree.push(std::move(node));
}

Node BestBoundTree::pop()
{
  Node node = std::move(const_cast<Node &>(tree.top()));
  tree.pop();
  return node;
}

bool BestBoundTree::empty()
{
  return tree.empty();
}

size_t BestBoundTree::size()
{
  return tree.size();
}

void DfsTree::push(Node &&node)
{
  tree.push(std::move(node));
}

Node DfsTree::pop()
{
  auto node = std::move(tree.top());
  tree.pop();
  return node;
}

size_t DfsTree::size()
{
  return tree.size();
}

bool DfsTree::empty()
{
  return tree.empty();
}

void BfsTree::push(Node &&node)
{
  tree.push(std::move(node));
}

Node BfsTree::pop()
{
  Node node = std::move(tree.front());
  tree.pop();
  return node;
}

bool BfsTree::empty()
{
  return tree.empty();
}

size_t BfsTree::size()
{
  return tree.size();
}

BranchingStrategy branchingStrategy(std::string strategy)
{
  for (auto &c : strategy)
    c = std::toupper(c);

  if (strategy == "BB" or strategy == "BESTBOUND" or strategy == "BEST_BOUND")
    return BranchingStrategy::BEST_BOUND;
  if (strategy == "BFS")
    return BranchingStrategy::BFS;
  return BranchingStrategy::DFS;
}

std::ostream &operator<<(std::ostream &os, BranchingStrategy b)
{
  if (b == BranchingStrategy::BEST_BOUND)
    return os << "BEST_BOUND";
  if (b == BranchingStrategy::BFS)
    return os << "BFS";
  return os << "DFS";
}
