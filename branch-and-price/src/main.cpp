#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>
#include <stack>
#include <tuple>
#include <ilcplex/ilocplex.h>

constexpr double EPS = 1e-6;

extern "C"
{
  typedef struct
  {
    long p;
    long w;
    int x;
    int index;
  } item;

  long combo(item *f, item *l, long c, long lb, long ub, int def, int relx);
}

std::vector<bool> pricing(std::vector<int> const &w, std::vector<double> const &p, long c, double &valor)
{
  valor = 0;
  std::vector<bool> newLambda(w.size());

  long soma = 0;
  std::vector<item> itens;
  for (int i = 0; i < w.size(); i++)
  {
    long pi = std::lround(p[i] / EPS);
    if (pi <= 0 || w[i] > c)
      continue;

    itens.push_back({pi, w[i], 0, i});
    soma += w[i];
  }

  if (itens.empty())
    return newLambda;

  if (soma <= c)
  {
    for (auto &i : itens)
    {
      newLambda[i.index] = true;
      valor += p[i.index];
    }
    return newLambda;
  }

  combo(&itens.front(), &itens.back(), c, 0, 0, 1, 0);
  for (auto &i : itens)
  {
    if (i.x)
    {
      newLambda[i.index] = true;
      valor += p[i.index];
    }
  }

  return newLambda;
}

int main(int argc, char **argv)
{
  if (argc < 2)
  {
    printf("Correct command: ./bnp ../instances/bpp/instance.BPP [UB]\n");
    return 0;
  }

  std::ifstream in(argv[1]);

  int n;
  long c;
  in >> n >> c;

  int UB = argc >= 3 ? std::stoi(argv[2]) : n + 1;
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

  std::vector<std::size_t> solution;
  double rootLB = -1;
  long treeSize = 0;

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

  std::stack<std::vector<std::tuple<int, int, int>>> q;
  q.push({});

  while (not q.empty())
  {
    auto top = q.top();
    q.pop();
    treeSize++;

    for (auto [separar, next_i, next_j] : top)
    {
      for (int k = 0; k < lambdaDesc.size(); k++)
      {
        if ((separar == 1 and lambdaDesc[k][next_i] and lambdaDesc[k][next_j]) or
            (separar == 2 and lambdaDesc[k][next_i] != lambdaDesc[k][next_j]))
          lambda[k].setUB(0.0);
      }
    }

    IloRangeArray br(env);
    for (auto [separar, i, j] : top)
    {
      if (separar == 1)
        br.add(x[i] + x[j] <= 1);
      else if (separar == 2)
        br.add(x[i] - x[j] == 0);
    }
    modelSP.add(br);

    int lb = -1;
    double custoReduzido = -1;
    while (true)
    {
      cplexPMR.solve();
      cplexPMR.getDuals(pi, constraints);

      if (top.empty())
        rootLB = cplexPMR.getObjValue();

      for (int i = 0; i < n; i++)
        objSP.setLinearCoef(x[i], pi[i]);
      cplexSP.solve();

      custoReduzido = 1 - cplexSP.getObjValue();
      if (custoReduzido >= -EPS)
      {
        lb = std::ceil(cplexPMR.getObjValue() - EPS);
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

    std::cout << "Reduced_Cost: " << custoReduzido << "\n";

    IloNumArray vals(env);
    cplexPMR.getValues(vals, lambda);
    double artVal = cplexPMR.getValue(art);

    modelSP.remove(br);
    br.end();

    for (auto [separar, next_i, next_j] : top)
    {
      for (int k = 0; k < lambdaDesc.size(); k++)
      {
        if ((separar == 1 and lambdaDesc[k][next_i] and lambdaDesc[k][next_j]) or
            (separar == 2 and lambdaDesc[k][next_i] != lambdaDesc[k][next_j]))
          lambda[k].setUB(IloInfinity);
      }
    }

    if (lb >= UB or artVal > EPS)
    {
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
      UB = lb;

      solution.clear();
      for (int k = 0; k < lambdaDesc.size(); k++)
      {
        if (vals[k] > 0.5)
          solution.push_back(k);
      }

      vals.end();
      continue;
    }

    std::vector<std::tuple<int, int, int>> next1(top);
    next1.emplace_back(1, best_i, best_j);
    q.push(next1);

    std::vector<std::tuple<int, int, int>> next2(top);
    next2.emplace_back(2, best_i, best_j);
    q.push(next2);

    vals.end();
  }

  double timeAfter = cplexPMR.getTime();

  std::cout << "Solution: " << std::endl;
  for (int k : solution)
  {
    std::cout << "- " << k << " {";
    bool first = true;
    for (int i = 0; i < n; i++)
      if (lambdaDesc[k][i])
      {
        std::cout << (first ? "" : ", ") << i;
        first = false;
      }
    std::cout << "}" << std::endl;
  }

  std::cout << "Columns: " << lambdaDesc.size() - n << std::endl;
  std::cout << "Total_Time: " << timeAfter - timeBefore << std::endl;
  std::cout << "LB: " << rootLB << std::endl;
  std::cout << "LB_Ceil: " << std::ceil(rootLB - EPS) << std::endl;
  std::cout << "UB: " << UB << std::endl;
  std::cout << "Tree_Size: " << treeSize << std::endl;
  std::cout << "Status: " << (solution.empty() ? "Infeasible" : "Optimal") << std::endl;

  env.end();
  return 0;
}
