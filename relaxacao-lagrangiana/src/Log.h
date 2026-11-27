#pragma once
#include "BranchAndBoundData.h"
#include <cstddef>
#include <limits>
#include <chrono>

constexpr auto COL_BEGIN = "┃";
constexpr auto COL_DIVIDER = "│";
constexpr auto COL_END = "┃";

constexpr auto TOP_BEGIN = "┏";
constexpr auto TOP_DIVIDER = "┯";
constexpr auto TOP_END = "┓";
constexpr auto TOP_LINE = "━";

constexpr auto MIDDLE_BEGIN = "┠";
constexpr auto MIDDLE_DIVIDER = "┼";
constexpr auto MIDDLE_END = "┨";
constexpr auto MIDDLE_LINE = "─";

constexpr auto BOTTOM_BEGIN = "┗";
constexpr auto BOTTOM_DIVIDER = "┷";
constexpr auto BOTTOM_END = "┛";
constexpr auto BOTTOM_LINE = "━";

constexpr auto NEW_INCUMBENT_SYMBOL = "✱";

constexpr std::chrono::milliseconds PRINT_INTERVAL{500};
constexpr int NODE_COLSIZE = 7;
constexpr int LEFT_COLSIZE = 7;
constexpr int OBJECTIVE_COLSIZE = 10;
constexpr int IINF_COLSIZE = 4;
constexpr int BEST_INTEGER_COLSIZE = 10;
constexpr int BEST_BOUND_COLSIZE = 10;
constexpr int ITCNT_COLSIZE = 9;
constexpr int GAP_COLSIZE = 6;
constexpr int DEPTH_COLSIZE = 5;
constexpr int TIME_COLSIZE = 9;
constexpr int PRECISION = 2;
constexpr double MAX_GAP = 999.99;

void logHeader();
void logFooter();
void logNode(BranchAndBoundData &data, size_t treeSize, bool feasible, int infeasibilities = -1, double objective = std::numeric_limits<double>::quiet_NaN(), int depth = -1);
