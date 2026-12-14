#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>
#include <ilcplex/ilocplex.h>
#include "Logger.h"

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
    std::cout << "Correct command: ./cg ../instances/bpp/instance.BPP\n";
    return 0;
  }

  std::ifstream in(argv[1]);

  int n;
  long c;
  in >> n >> c;

  std::vector<int> w(n);
  for (auto &i : w)
    in >> i;

  IloEnv env;
  IloModel model(env);

  IloNumVarArray lambda(env, n, 0.0, IloInfinity, ILOFLOAT);
  IloObjective obj = IloMinimize(env, IloSum(lambda));
  model.add(obj);

  IloRangeArray constraints(env);
  for (int i = 0; i < n; i++)
    constraints.add(lambda[i] == 1);
  model.add(constraints);

  IloCplex cplex(model);
  cplex.setOut(env.getNullStream());

  double timeBefore = cplex.getTime();

  ProgressTable table({
      {"Iter", 7},
      {"Master Obj", 10, 2},
      {"Reduced Cost", 12, 4},
  });
  table.header();

  long iteration = 0;
  while (true)
  {
    iteration++;
    cplex.solve();

    std::vector<double> p(n);
    for (int i = 0; i < n; i++)
      p[i] = cplex.getDual(constraints[i]);

    double valor;
    auto newLambda = pricing(w, p, c, valor);

    double custoReduzido = 1 - valor;
    bool convergiu = custoReduzido >= -EPS;

    table.row({iteration, cplex.getObjValue(), custoReduzido}, false, convergiu);

    if (convergiu)
      break;

    IloNumColumn col = obj(1.0);
    for (int i = 0; i < n; i++)
    {
      if (newLambda[i])
        col += constraints[i](1.0);
    }
    lambda.add(IloNumVar(col, 0.0, IloInfinity, ILOFLOAT));
    col.end();
  }

  table.footer();

  double timeAfter = cplex.getTime();

  logSummary({
      {"Columns", lambda.getSize() - n},
      {"Total_Time", timeAfter - timeBefore},
      {"LB", cplex.getObjValue()},
      {"LB_Ceil", std::ceil(cplex.getObjValue() - EPS)},
      {"Status", cplex.getStatus()},
  });

  env.end();
  return 0;
}
