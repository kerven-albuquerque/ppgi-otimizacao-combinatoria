#include "separation.h"
#include <tuple>

constexpr double EPS = 1e-5;

vector<vector<int>> MaxBack(double **x, int n)
{
  vector<vector<int>> sol;
  vector<bool> covered(n, false);
  int nCovered = 0;

  for (int kStart = 0; kStart < n and nCovered < n / 2; kStart++)
  {
    if (covered[kStart])
      continue;

    vector<int> s = {kStart};
    vector<int> sk = {kStart};
    vector<bool> inSk(n, false);

    vector<double> maxback_val(n);
    for (int j = 0; j < n; j++)
      maxback_val[j] = (j == kStart) ? -1 : x[min(kStart, j)][max(kStart, j)];

    inSk[kStart] = true;

    double cut_val = 2;
    double mincut_val = cut_val;

    for (int k = 1; k < n - 1; k++)
    {
      int i = std::max_element(maxback_val.begin(), maxback_val.end()) - maxback_val.begin();

      cut_val += 2 - 2 * maxback_val[i];

      sk.push_back(i);
      inSk[i] = true;
      maxback_val[i] = -1;

      for (int j = 0; j < n; j++)
      {
        if (inSk[j])
          continue;
        maxback_val[j] += x[min(i, j)][max(i, j)];
      }

      if (cut_val < mincut_val)
      {
        mincut_val = cut_val;
        s = sk;
      }
    }

    if (mincut_val < 2 - EPS)
    {
      for (int v : s)
        if (!covered[v])
        {
          covered[v] = true;
          nCovered++;
        }
      sol.push_back(s);
    }
    else
    {
      covered[kStart] = true;
      nCovered++;
    }
  }

  return sol;
}

tuple<double, int, int> MinCut_MaxBack(vector<bool> &inactive, double **x, int n)
{
  vector<bool> inSk(n, false);
  vector<double> maxback_val(x[0], x[0] + n);

  inSk[0] = true;
  maxback_val[0] = -1;
  for (int k = 1; k < n; k++)
    if (inactive[k])
      maxback_val[k] = -1;

  int s = 0;
  int t = 0;
  double cut_val = 0;

  for (int k = 1; k < n; k++)
  {
    int i = std::max_element(maxback_val.begin(), maxback_val.end()) - maxback_val.begin();

    if (maxback_val[i] < 0)
      break;

    s = t;
    t = i;
    cut_val = maxback_val[i];

    inSk[i] = true;
    maxback_val[i] = -1;

    for (int j = 0; j < n; j++)
    {
      if (inactive[j] or inSk[j])
        continue;
      maxback_val[j] += x[min(i, j)][max(i, j)];
    }
  }

  return {cut_val, s, t};
}

void MinCut_Shrink(vector<bool> &inactive, vector<vector<int>> &members, double **x, int n, int s, int t)
{
  inactive[t] = true;
  members[s].insert(members[s].end(), members[t].begin(), members[t].end());
  members[t].clear();

  for (int i = 0; i < n; i++)
  {
    if (inactive[i] or i == s)
      continue;
    x[min(i, s)][max(i, s)] += x[min(i, t)][max(i, t)];
  }
}

vector<vector<int>> MinCut(double **x, int n)
{
  vector<vector<int>> sol;

  double **w = new double *[n];
  for (int i = 0; i < n; i++)
  {
    w[i] = new double[n];
    for (int j = i + 1; j < n; j++)
      w[i][j] = x[i][j];
  }

  vector<bool> inactive(n, false);

  vector<vector<int>> members(n);
  for (int i = 0; i < n; i++)
    members[i] = {i};

  for (int k = 1; k < n; k++)
  {
    auto [cut_val, s, t] = MinCut_MaxBack(inactive, w, n);
    if (cut_val < 2 - EPS)
      sol.push_back(members[t]);
    MinCut_Shrink(inactive, members, w, n, s, t);
  }

  for (int i = 0; i < n; i++)
    delete[] w[i];
  delete[] w;

  return sol;
}