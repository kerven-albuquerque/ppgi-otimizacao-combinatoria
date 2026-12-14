#include "BranchingTreeLog.h"

namespace
{
  std::vector<Column> buildColumns(std::vector<Column> const &extraColumns)
  {
    std::vector<Column> columns = {
        {"Node", 7},
        {"Left", 7},
        {"Objective", 10, 2},
    };
    columns.insert(columns.end(), extraColumns.begin(), extraColumns.end());
    columns.push_back({"Best Integ", 10, 2});
    columns.push_back({"Best Bound", 10, 2});
    columns.push_back({"Gap", 6, 2, "%"});
    return columns;
  }
}

BranchingTreeLog::BranchingTreeLog(std::vector<Column> extraColumns)
    : extraCount(extraColumns.size()),
      table(buildColumns(extraColumns))
{
  table.header();
}

void BranchingTreeLog::open(double bound)
{
  openBounds.insert(bound);
}

void BranchingTreeLog::close(double bound)
{
  auto it = openBounds.find(bound);
  if (it != openBounds.end())
    openBounds.erase(it);
}

void BranchingTreeLog::incumbent(double value)
{
  bestInteger = value;
  pendingIncumbent = true;
}

void BranchingTreeLog::node(Cell objective, std::vector<Cell> const &extras)
{
  nodeCount++;
  lastNodePrinted = print(objective, extras, false);
}

void BranchingTreeLog::finish(std::vector<Cell> const &extras)
{
  if (not lastNodePrinted)
    print(std::nullopt, extras, true);
  table.footer();
}

long BranchingTreeLog::nodes() const
{
  return nodeCount;
}

bool BranchingTreeLog::print(Cell objective, std::vector<Cell> const &extras, bool force)
{
  Cell bestBound = openBounds.empty() ? bestInteger : Cell(*openBounds.begin());

  std::vector<Cell> values = {nodeCount, openBounds.size(), objective};
  for (size_t i = 0; i < extraCount; i++)
    values.push_back(i < extras.size() ? extras[i] : std::nullopt);
  values.push_back(bestInteger);
  values.push_back(bestBound);
  values.push_back(relativeGap(bestInteger, bestBound));

  bool printed = table.row(values, pendingIncumbent, force);
  pendingIncumbent = false;
  return printed;
}
