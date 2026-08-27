#include "Data.h"
#include "hungarian.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <list>
#include <chrono>
#include <functional>
#include <queue>
#include <stack>
#include <limits>
#include <cstring>
using namespace std;

constexpr double FORBIDDEN = 99999999;
double **cost;
double upperBound;
size_t n;

struct Node
{
  vector<pair<int, int>> forbidden_arcs;
  vector<vector<int>> subtours;
  double lower_bound;
  int chosen;
  bool feasible;
};

vector<vector<int>> getSubtours(hungarian_problem_t const &p)
{
  int n = p.num_rows;
  vector<bool> visited(n, false);
  vector<vector<int>> subtours;

  for (int i = 0; i < n; i++)
  {
    if (visited[i])
      continue;

    subtours.emplace_back();
    subtours.back().push_back(i + 1);

    while (not visited[i])
    {
      visited[i] = true;
      i = find(p.assignment[i], p.assignment[i] + n, 1) - p.assignment[i];
      subtours.back().push_back(i + 1);
    }
  }

  return subtours;
}

int getChosen(vector<vector<int>> const &subtours)
{
  int chosen = 0;
  for (int i = 1; i < subtours.size(); i++)
    if (subtours[i].size() < subtours[chosen].size())
      chosen = i;
  return chosen;
}

bool isFeasible(vector<vector<int>> const &subtours)
{
  return subtours.size() == 1;
}

void updateNode(Node &node, Data &data)
{
  hungarian_problem_t p;

  for (auto [i, j] : node.forbidden_arcs)
    cost[i - 1][j - 1] = FORBIDDEN;

  int mode = HUNGARIAN_MODE_MINIMIZE_COST;
  hungarian_init(&p, cost, n, n, mode);

  node.lower_bound = hungarian_solve(&p);

  node.subtours = getSubtours(p);
  node.chosen = getChosen(node.subtours);
  node.feasible = isFeasible(node.subtours);

  for (auto [i, j] : node.forbidden_arcs)
    cost[i - 1][j - 1] = data.getDistance(i, j);

  hungarian_free(&p);
}

void initCostMatrix(Data &data)
{
  n = data.getDimension();

  cost = new double *[n];
  for (int i = 0; i < n; i++)
  {
    cost[i] = new double[n];
    for (int j = 0; j < n; j++)
      cost[i][j] = data.getDistance(i + 1, j + 1);
  }
}

void freeCostMatrix()
{
  for (int i = 0; i < n; i++)
    delete[] cost[i];
  delete[] cost;
}

template <class TreeContainer>
void branchAndBound(Data &data, TreeContainer &tree)
{
  auto root = Node();
  updateNode(root, data);
  tree.push(move(root));

  while (not tree.empty())
  {
    auto node = tree.pop();

    if (node.lower_bound > upperBound)
      continue;

    if (node.feasible)
    {
      upperBound = min(upperBound, node.lower_bound);
      continue;
    }

    auto &subtour = node.subtours[node.chosen];

    for (int i = 1; i < subtour.size(); i++)
    {
      auto next = Node();
      next.forbidden_arcs = node.forbidden_arcs;
      next.forbidden_arcs.emplace_back(subtour[i - 1], subtour[i]);
      updateNode(next, data);
      if (next.lower_bound <= upperBound)
        tree.push(move(next));
    }
  }
}

bool compareNodes(Node const &a, Node const &b)
{
  return a.lower_bound > b.lower_bound;
};

struct MinLBTree
{
  using TreeType = priority_queue<Node, vector<Node>, decltype(&compareNodes)>;
  TreeType tree = TreeType(&compareNodes);

  void push(Node &&node)
  {
    tree.push(move(node));
  }

  Node pop()
  {
    Node node = move(const_cast<Node &>(tree.top()));
    tree.pop();
    return node;
  }

  bool empty()
  {
    return tree.empty();
  }
};

struct DfsTree
{
  stack<Node> tree = stack<Node>();

  void push(Node &&node)
  {
    tree.push(move(node));
  }

  Node pop()
  {
    Node node = move(tree.top());
    tree.pop();
    return node;
  }

  bool empty()
  {
    return tree.empty();
  }
};

struct BfsTree
{
  queue<Node> tree = queue<Node>();

  void push(Node &&node)
  {
    tree.push(move(node));
  }

  Node pop()
  {
    Node node = move(tree.front());
    tree.pop();
    return node;
  }

  bool empty()
  {
    return tree.empty();
  }
};

int main(int argc, char **argv)
{
  if (argc < 4)
    upperBound = numeric_limits<double>::infinity();
  else
    upperBound = stod(argv[3]);

  auto data = Data(2, argv[1]);
  data.read();
  size_t n = data.getDimension();

  initCostMatrix(data);

  auto t1 = chrono::steady_clock::now();

  if (strcmp(argv[2], "MIN") == 0)
  {
    auto tree = MinLBTree();
    branchAndBound(data, tree);
  }
  else if (strcmp(argv[2], "DFS") == 0)
  {
    auto tree = DfsTree();
    branchAndBound(data, tree);
  }
  else if (strcmp(argv[2], "BFS") == 0)
  {
    auto tree = BfsTree();
    branchAndBound(data, tree);
  }

  auto t2 = chrono::steady_clock::now();
  auto d = chrono::duration_cast<chrono::milliseconds>(t2 - t1);

  freeCostMatrix();

  cout << data.getInstanceName() << ","
       << argv[2] << ","
       << upperBound << ","
       << d.count() << endl;

  return 0;
}
