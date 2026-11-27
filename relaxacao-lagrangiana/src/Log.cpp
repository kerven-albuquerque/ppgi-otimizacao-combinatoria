#include "Log.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
#include <cmath>

namespace
{
  constexpr int COL_WIDTHS[] = {
      1,
      NODE_COLSIZE,
      LEFT_COLSIZE,
      OBJECTIVE_COLSIZE,
      IINF_COLSIZE,
      BEST_INTEGER_COLSIZE,
      BEST_BOUND_COLSIZE,
      ITCNT_COLSIZE,
      GAP_COLSIZE + 1,
      DEPTH_COLSIZE,
      TIME_COLSIZE + 2,
  };
  constexpr int COL_COUNT = sizeof(COL_WIDTHS) / sizeof(COL_WIDTHS[0]);

  std::string repeat(char const *s, int n)
  {
    std::string result;
    for (int i = 0; i < n; i++)
      result += s;
    return result;
  }

  void printBorder(char const *begin, char const *line, char const *divider, char const *end)
  {
    std::clog << begin;
    for (int i = 0; i < COL_COUNT; i++)
      std::clog << repeat(line, COL_WIDTHS[i] + 2) << (i + 1 < COL_COUNT ? divider : end);
    std::clog << "\n";
  }
}

void logHeader()
{
  std::clog << "\n";
  printBorder(TOP_BEGIN, TOP_LINE, TOP_DIVIDER, TOP_END);

  std::clog << COL_BEGIN << "   " << COL_DIVIDER
            << " " << std::setw(NODE_COLSIZE) << "Node" << " " << COL_DIVIDER
            << " " << std::setw(LEFT_COLSIZE) << "Left" << " " << COL_DIVIDER
            << " " << std::setw(OBJECTIVE_COLSIZE) << "Objective" << " " << COL_DIVIDER
            << " " << std::setw(IINF_COLSIZE) << "IInf" << " " << COL_DIVIDER
            << " " << std::setw(BEST_INTEGER_COLSIZE) << "Best Integ" << " " << COL_DIVIDER
            << " " << std::setw(BEST_BOUND_COLSIZE) << "Best Bound" << " " << COL_DIVIDER
            << " " << std::setw(ITCNT_COLSIZE) << "ItCnt" << " " << COL_DIVIDER
            << " " << std::setw(GAP_COLSIZE + 1) << "Gap" << " " << COL_DIVIDER
            << " " << std::setw(DEPTH_COLSIZE) << "Depth" << " " << COL_DIVIDER
            << " " << std::setw(TIME_COLSIZE + 2) << "Time" << " " << COL_END
            << "\n";

  printBorder(MIDDLE_BEGIN, MIDDLE_LINE, MIDDLE_DIVIDER, MIDDLE_END);
}

void logFooter()
{
  printBorder(BOTTOM_BEGIN, BOTTOM_LINE, BOTTOM_DIVIDER, BOTTOM_END);
  std::clog << "\n";
}

void logNode(BranchAndBoundData &data, size_t treeSize, bool feasible, int infeasibilities, double objective, int depth)
{
  bool newIncumbent = feasible and objective < data.upperBound;

  auto now = std::chrono::steady_clock::now();
  bool dueByTime = now - data.lastPrintTime >= PRINT_INTERVAL;
  if (not newIncumbent and not dueByTime)
    return;
  data.lastPrintTime = now;

  double elapsedSeconds = std::chrono::duration<double>(now - data.startTime).count();

  std::clog << std::fixed << std::setprecision(PRECISION);

  std::clog << COL_BEGIN << " " << (newIncumbent ? NEW_INCUMBENT_SYMBOL : " ") << " " << COL_DIVIDER;

  std::clog << " " << std::setw(NODE_COLSIZE) << data.nodeCount << " " << COL_DIVIDER
            << " " << std::setw(LEFT_COLSIZE) << treeSize << " " << COL_DIVIDER;

  if (std::isnan(objective))
    std::clog << " " << std::string(OBJECTIVE_COLSIZE, ' ') << " " << COL_DIVIDER;
  else
    std::clog << " " << std::setw(OBJECTIVE_COLSIZE) << objective << " " << COL_DIVIDER;

  if (infeasibilities > 0)
    std::clog << " " << std::setw(IINF_COLSIZE) << infeasibilities << " " << COL_DIVIDER;
  else
    std::clog << " " << std::string(IINF_COLSIZE, ' ') << " " << COL_DIVIDER;

  double bestBound = objective;
  if (not data.activeBounds.empty())
    bestBound = std::min(bestBound, *data.activeBounds.begin());

  bool hasIncumbent = data.hasIncumbent or newIncumbent;

  double bestInteger = data.upperBound;
  if (newIncumbent)
    bestInteger = objective;

  double gap = std::abs(bestBound - bestInteger) / (1e-10 + std::abs(bestInteger)) * 100;

  if (not hasIncumbent)
    std::clog << " " << std::string(BEST_INTEGER_COLSIZE, ' ') << " " << COL_DIVIDER;
  else
    std::clog << " " << std::setw(BEST_INTEGER_COLSIZE) << bestInteger << " " << COL_DIVIDER;

  if (std::isnan(bestBound))
    std::clog << " " << std::string(BEST_BOUND_COLSIZE, ' ') << " " << COL_DIVIDER;
  else
    std::clog << " " << std::setw(BEST_BOUND_COLSIZE) << bestBound << " " << COL_DIVIDER;

  std::clog << " " << std::setw(ITCNT_COLSIZE) << data.iterationCount << " " << COL_DIVIDER;

  if (not hasIncumbent or std::isnan(gap) or gap > MAX_GAP)
    std::clog << " " << std::string(GAP_COLSIZE + 1, ' ') << " " << COL_DIVIDER;
  else
    std::clog << " " << std::setw(GAP_COLSIZE) << gap << "%" << " " << COL_DIVIDER;

  if (depth < 0)
    std::clog << " " << std::string(DEPTH_COLSIZE, ' ') << " " << COL_DIVIDER;
  else
    std::clog << " " << std::setw(DEPTH_COLSIZE) << depth << " " << COL_DIVIDER;

  std::clog << " " << std::setw(TIME_COLSIZE) << elapsedSeconds << " s" << " " << COL_END;

  std::clog << "\n";
}
