#pragma once
// Módulo de logs compartilhado pelos algoritmos.
//
// - ProgressTable: tabela de progresso em std::clog (vai para o .log do script run).
// - logSummary: resumo final em linhas "Chave: valor" no std::cout (lido pela função field() do run).
//
// Uso no makefile de cada projeto: acrescentar -I../common aos includes e compilar ../common/Logger.cpp.

#include <chrono>
#include <initializer_list>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

struct Column
{
  std::string name;
  int width;
  int precision = 0;
  std::string suffix = "";
};

// Célula sem valor (std::nullopt) é impressa em branco.
using Cell = std::optional<double>;

class ProgressTable
{
public:
  // As colunas de marcador (✱) e de tempo são adicionadas automaticamente.
  explicit ProgressTable(std::vector<Column> columns,
                         std::chrono::milliseconds interval = std::chrono::milliseconds(500),
                         std::ostream &out = std::clog);

  void header();
  void footer();

  // Imprime a linha se já passou o intervalo desde a última, se highlight (nova incumbente, marcada com ✱)
  // ou se force. values deve ter uma entrada por coluna, na ordem do construtor.
  // Retorna se a linha foi impressa.
  bool row(std::vector<Cell> const &values, bool highlight = false, bool force = false);

  // Indica se a próxima chamada a row() sem highlight/force seria impressa.
  bool due() const;

  // Segundos desde a construção da tabela.
  double elapsed() const;

private:
  std::vector<Column> columns;
  std::chrono::milliseconds interval;
  std::ostream &out;

  std::chrono::steady_clock::time_point const startTime;
  std::chrono::steady_clock::time_point lastPrintTime;

  void border(char const *begin, char const *line, char const *divider, char const *end);
};

// Gap relativo em % para problemas de minimização: (bestInteger - bestBound) / |bestInteger|.
// Sem valor se faltar alguma das cotas ou se o gap passar de maxGap.
Cell relativeGap(Cell bestInteger, Cell bestBound, double maxGap = 999.99);

struct SummaryField
{
  std::string key;
  std::string value;

  template <typename T>
  SummaryField(std::string key, T const &v) : key(std::move(key))
  {
    std::ostringstream s;
    s.precision(10);
    s << v;
    value = s.str();
  }
};

// Exemplo: logSummary({{"UB", ub}, {"LB", lb}, {"Status", "Optimal"}, {"Total_Time", t}});
void logSummary(std::initializer_list<SummaryField> fields, std::ostream &out = std::cout);
