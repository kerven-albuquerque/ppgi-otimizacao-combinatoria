#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>
#include <stack>
#include <ilcplex/ilocplex.h>
#include "Logger.h"
#include "BranchingTreeLog.h"

constexpr double EPS = 1e-6;

struct Branching
{
  bool separar;
  int i;
  int j;
};

struct Node
{
  std::vector<Branching> branchings;
  int parentLB;
};

int main(int argc, char **argv)
{
  if (argc < 2)
  {
    std::cout << "Correct command: ./bnp ../instances/bpp/instance.BPP [UB]\n";
    return 0;
  }

  std::ifstream in(argv[1]);

  int n;
  long c;
  in >> n >> c;

  int upperBound = argc >= 3 ? std::stoi(argv[2]) : n + 1;
  const int M = n + 1;

  std::vector<int> w(n);
  for (auto &i : w)
    in >> i;

  std::vector<std::vector<bool>> lambdaDesc;
  for (int i = 0; i < n; i++)
  {
    std::vector<bool> v(n);
    v[i] = true;
    lambdaDesc.push_back(v);
  }

  double rootLB = -1;

  IloEnv env;

  IloModel modelPMR(env);
  IloCplex cplexPMR(modelPMR);
  cplexPMR.setOut(env.getNullStream());

  IloModel modelSP(env);
  IloCplex cplexSP(modelSP);
  cplexSP.setOut(env.getNullStream());
  cplexSP.setParam(IloCplex::Param::MIP::Tolerances::MIPGap, 0);

  IloNumVarArray lambda(env, n, 0.0, IloInfinity, ILOFLOAT);
  IloNumVar art(env, 0.0, IloInfinity, ILOFLOAT);
  IloObjective obj = IloMinimize(env, IloSum(lambda) + M * art);
  modelPMR.add(obj);

  IloRangeArray constraints(env);
  for (int i = 0; i < n; i++)
    constraints.add(lambda[i] + art == 1);
  modelPMR.add(constraints);

  IloBoolVarArray x(env, n);

  IloExpr cap(env);
  for (int i = 0; i < n; i++)
    cap += w[i] * x[i];
  modelSP.add(cap <= c);
  cap.end();

  IloObjective objSP = IloMaximize(env);
  modelSP.add(objSP);

  IloNumArray pi(env, n);

  double timeBefore = cplexPMR.getTime();

  BranchingTreeLog treeLog({{"Depth", 5}, {"Columns", 7}});

  std::stack<Node> branchingTree;
  branchingTree.push({{}, 0});
  treeLog.open(0);

  bool hasIncumbent = false;

  while (not branchingTree.empty())
  {
    auto [top, parentLB] = branchingTree.top();
    branchingTree.pop();
    treeLog.close(parentLB);

    for (auto [separar, next_i, next_j] : top)
    {
      for (int k = 0; k < lambdaDesc.size(); k++)
      {
        if ((separar and lambdaDesc[k][next_i] and lambdaDesc[k][next_j]) or
            (not separar and lambdaDesc[k][next_i] != lambdaDesc[k][next_j]))
          lambda[k].setUB(0.0);
      }
    }

    IloRangeArray br(env);
    for (auto [separar, i, j] : top)
    {
      if (separar)
        br.add(x[i] + x[j] <= 1);
      else
        br.add(x[i] - x[j] == 0);
    }
    modelSP.add(br);

    int lowerBound = -1;
    while (true)
    {
      cplexPMR.solve();
      cplexPMR.getDuals(pi, constraints);

      if (top.empty())
        rootLB = cplexPMR.getObjValue();

      for (int i = 0; i < n; i++)
        objSP.setLinearCoef(x[i], pi[i]);
      cplexSP.solve();

      double custoReduzido = 1 - cplexSP.getObjValue();
      if (custoReduzido >= -EPS)
      {
        lowerBound = std::ceil(cplexPMR.getObjValue() - EPS);
        break;
      }

      std::vector<bool> newLambda(n);
      IloNumColumn col = obj(1.0);

      for (int i = 0; i < n; i++)
      {
        newLambda[i] = (cplexSP.getValue(x[i]) > 0.5);
        if (newLambda[i])
          col += constraints[i](1.0);
      }

      lambda.add(IloNumVar(col, 0.0, IloInfinity, ILOFLOAT));
      lambdaDesc.push_back(newLambda);
      col.end();
    }

    IloNumArray vals(env);
    cplexPMR.getValues(vals, lambda);
    double artVal = cplexPMR.getValue(art);
    double nodeObj = cplexPMR.getObjValue();
    int depth = top.size();

    modelSP.remove(br);
    br.end();

    for (auto [separar, next_i, next_j] : top)
    {
      for (int k = 0; k < lambdaDesc.size(); k++)
      {
        if ((separar and lambdaDesc[k][next_i] and lambdaDesc[k][next_j]) or
            (not separar and lambdaDesc[k][next_i] != lambdaDesc[k][next_j]))
          lambda[k].setUB(IloInfinity);
      }
    }

    if (lowerBound >= upperBound or artVal > EPS)
    {
      treeLog.node(artVal > EPS ? std::nullopt : Cell(nodeObj), {depth, lambdaDesc.size() - n});
      vals.end();
      continue;
    }

    int best_i = -1;
    int best_j = -1;
    double best_val = EPS;

    for (int i = 0; i < n; i++)
    {
      for (int j = i + 1; j < n; j++)
      {
        double val = 0;
        for (int k = 0; k < lambdaDesc.size(); k++)
        {
          if (lambdaDesc[k][i] and lambdaDesc[k][j])
            val += vals[k];
        }

        if (std::abs(val - 0.5) < std::abs(best_val - 0.5))
        {
          best_val = val;
          best_i = i;
          best_j = j;
        }
      }
    }

    if (best_i == -1)
    {
      upperBound = lowerBound;
      hasIncumbent = true;
      treeLog.incumbent(upperBound);

      treeLog.node(nodeObj, {depth, lambdaDesc.size() - n});
      vals.end();
      continue;
    }

    std::vector<Branching> next1(top);
    next1.emplace_back(true, best_i, best_j);
    branchingTree.push({next1, lowerBound});
    treeLog.open(lowerBound);

    std::vector<Branching> next2(top);
    next2.emplace_back(false, best_i, best_j);
    branchingTree.push({next2, lowerBound});
    treeLog.open(lowerBound);

    treeLog.node(nodeObj, {depth, lambdaDesc.size() - n});
    vals.end();
  }

  treeLog.finish({std::nullopt, lambdaDesc.size() - n});

  double timeAfter = cplexPMR.getTime();

  logSummary({
      {"Columns", lambdaDesc.size() - n},
      {"Total_Time", timeAfter - timeBefore},
      {"LB", rootLB},
      {"LB_Ceil", std::ceil(rootLB - EPS)},
      {"UB", upperBound},
      {"Tree_Size", treeLog.nodes()},
      {"Status", hasIncumbent ? "Optimal" : "Infeasible"},
  });

  env.end();
  return 0;
}
