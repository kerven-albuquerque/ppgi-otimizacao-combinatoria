#include "Node.h"
#include <algorithm>

Node::Node(LagrangianRelaxation &p, double upperBound)
{
  lambda.assign(p.n, 0);
  update(p, upperBound);
}

Node Node::child(std::pair<int, int> newForbiddenArc, LagrangianRelaxation &p, double upperBound)
{
  auto next = Node();
  next.forbiddenArcs = forbiddenArcs;
  next.forbiddenArcs.push_back(newForbiddenArc);
  next.lambda = lambda;
  next.update(p, upperBound);
  return next;
}

void Node::update(LagrangianRelaxation &p, double upperBound)
{
  auto [lb, edges, bestLambda, iterationCount] = p.subgradient(forbiddenArcs, upperBound, lambda);
  lowerBound = lb;
  iterations = iterationCount;

  size_t vMaxDegree = 0;
  maxDegree = 2;

  std::vector<int> degree(p.n, 0);
  for (auto [u, v] : edges)
  {
    if (++degree[u] > maxDegree)
    {
      vMaxDegree = u;
      maxDegree = degree[u];
    }
    if (++degree[v] > maxDegree)
    {
      vMaxDegree = v;
      maxDegree = degree[v];
    }
  }

  feasible = maxDegree == 2;

  infeasibilities = 0;
  for (auto d : degree)
    if (d != 2)
      infeasibilities++;

  if (not feasible)
    for (auto e : edges)
      if (e.first == vMaxDegree or e.second == vMaxDegree)
        chosenEdges.push_back(e);

  lambda = bestLambda;
}
