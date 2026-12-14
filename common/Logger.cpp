#include "Logger.h"
#include <algorithm>
#include <cmath>
#include <iomanip>

namespace
{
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

  constexpr auto HIGHLIGHT_SYMBOL = "✱";

  // Largura visível de uma coluna: o maior entre a largura pedida e o nome, mais o sufixo.
  int fullWidth(Column const &c)
  {
    return std::max<int>(c.width + c.suffix.size(), c.name.size());
  }
}

ProgressTable::ProgressTable(std::vector<Column> columns, std::chrono::milliseconds interval, std::ostream &out)
    : columns(std::move(columns)),
      interval(interval),
      out(out),
      startTime(std::chrono::steady_clock::now()),
      lastPrintTime(startTime - interval)
{
  this->columns.push_back({"Time", 9, 2, " s"});
}

void ProgressTable::border(char const *begin, char const *line, char const *divider, char const *end)
{
  std::ostringstream s;
  s << begin;

  // coluna do marcador
  for (int i = 0; i < 3; i++)
    s << line;

  for (auto const &c : columns)
  {
    s << divider;
    for (int i = 0; i < fullWidth(c) + 2; i++)
      s << line;
  }
  s << end << "\n";
  out << s.str();
}

void ProgressTable::header()
{
  out << "\n";
  border(TOP_BEGIN, TOP_LINE, TOP_DIVIDER, TOP_END);

  std::ostringstream s;
  s << COL_BEGIN << "   ";
  for (auto const &c : columns)
    s << COL_DIVIDER << " " << std::setw(fullWidth(c)) << c.name << " ";
  s << COL_END << "\n";
  out << s.str();

  border(MIDDLE_BEGIN, MIDDLE_LINE, MIDDLE_DIVIDER, MIDDLE_END);
}

void ProgressTable::footer()
{
  border(BOTTOM_BEGIN, BOTTOM_LINE, BOTTOM_DIVIDER, BOTTOM_END);
  out << "\n";
}

bool ProgressTable::due() const
{
  return std::chrono::steady_clock::now() - lastPrintTime >= interval;
}

double ProgressTable::elapsed() const
{
  return std::chrono::duration<double>(std::chrono::steady_clock::now() - startTime).count();
}

bool ProgressTable::row(std::vector<Cell> const &values, bool highlight, bool force)
{
  if (not highlight and not force and not due())
    return false;

  lastPrintTime = std::chrono::steady_clock::now();

  std::vector<Cell> cells(values);
  cells.resize(columns.size() - 1);
  cells.push_back(elapsed());

  std::ostringstream s;
  s << std::fixed;
  s << COL_BEGIN << " " << (highlight ? HIGHLIGHT_SYMBOL : " ") << " ";

  for (size_t i = 0; i < columns.size(); i++)
  {
    auto const &c = columns[i];
    s << COL_DIVIDER << " ";

    if (not cells[i] or std::isnan(*cells[i]))
      s << std::string(fullWidth(c), ' ');
    else
      s << std::setw(fullWidth(c) - c.suffix.size()) << std::setprecision(c.precision) << *cells[i] << c.suffix;

    s << " ";
  }
  s << COL_END << "\n";
  out << s.str();
  return true;
}

Cell relativeGap(Cell bestInteger, Cell bestBound, double maxGap)
{
  if (not bestInteger or not bestBound or std::isnan(*bestInteger) or std::isnan(*bestBound))
    return std::nullopt;

  double gap = std::max(0.0, *bestInteger - *bestBound) / (1e-10 + std::abs(*bestInteger)) * 100;
  if (gap > maxGap)
    return std::nullopt;
  return gap;
}

void logSummary(std::initializer_list<SummaryField> fields, std::ostream &out)
{
  for (auto const &f : fields)
    out << f.key << ": " << f.value << "\n";
  out.flush();
}
