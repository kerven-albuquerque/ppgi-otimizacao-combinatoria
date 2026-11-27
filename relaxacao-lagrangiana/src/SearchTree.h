#pragma once
#include "Node.h"
#include <queue>
#include <stack>
#include <vector>
#include <string>
#include <cctype>
#include <ostream>

template <class Tree>
concept SearchTree = requires(Tree tree, Node &&node) {
  { tree.push(std::move(node)) } -> std::same_as<void>;
  { tree.pop() } -> std::same_as<Node>;
  { tree.empty() } -> std::same_as<bool>;
  { tree.size() } -> std::same_as<size_t>;
} and std::default_initializable<Tree>;

class BestBoundTree
{
  static bool compareNodes(Node const &a, Node const &b);
  using TreeType = std::priority_queue<Node, std::vector<Node>, decltype(&compareNodes)>;

  TreeType tree = TreeType(&compareNodes);

public:
  void push(Node &&node);
  Node pop();
  bool empty();
  size_t size();
};

class DfsTree
{
  std::stack<Node> tree;

public:
  void push(Node &&node);
  Node pop();
  bool empty();
  size_t size();
};

class BfsTree
{
  std::queue<Node> tree;

public:
  void push(Node &&node);
  Node pop();
  bool empty();
  size_t size();
};

enum class BranchingStrategy
{
  BEST_BOUND,
  DFS,
  BFS
};

BranchingStrategy branchingStrategy(std::string strategy);
std::ostream &operator<<(std::ostream &os, BranchingStrategy b);
