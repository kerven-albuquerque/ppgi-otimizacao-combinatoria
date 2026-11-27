#include "Node.h"
#include <algorithm>

Node::Node(MinimumAssignment &p)
{
  update(p);
}

Node Node::child(std::pair<int, int> newForbiddenArc, MinimumAssignment &p)
{
  auto next = Node();
  next.forbiddenArcs = forbiddenArcs;
  next.forbiddenArcs.push_back(newForbiddenArc);
  next.update(p);
  return next;
}

void Node::update(MinimumAssignment &p)
{
  auto [lb, assignment] = p.solve(forbiddenArcs);
  lowerBound = lb;
  updateSubtours(assignment, p.n);
  updateChosen();
  updateFeasible();
}

void Node::updateSubtours(int **assignment, int n)
{
  std::vector<bool> visited(n, false);
  subtours.clear();

  for (int i = 0; i < n; i++)
  {
    if (visited[i])
      continue;

    auto current = i;
    subtours.emplace_back();
    subtours.back().push_back(current + 1);

    while (not visited[current])
    {
      visited[current] = true;
      current = std::find(assignment[current],
                          assignment[current] + n,
                          1) -
                assignment[current];
      subtours.back().push_back(current + 1);
    }
  }
}

void Node::updateChosen()
{
  chosen = 0;
  for (unsigned i = 1; i < subtours.size(); i++)
    if (subtours[i].size() < subtours[chosen].size())
      chosen = i;
}

void Node::updateFeasible()
{
  feasible = subtours.size() == 1;
}
