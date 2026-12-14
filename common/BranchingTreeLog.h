#pragma once
// Log de progresso de algoritmos com árvore de branching (problemas de minimização).
//
// Colunas: Node, Left, Objective, [extras...], Best Integ, Best Bound, Gap, Time.
// Mantém internamente as cotas dos nós abertos (que dão Left, Best Bound e Gap) e a contagem de nós processados.
// O cabeçalho é impresso na construção e o rodapé em finish().

#include "Logger.h"
#include <set>

class BranchingTreeLog
{
public:
  explicit BranchingTreeLog(std::vector<Column> extraColumns = {});

  // Nó entrou na árvore com a cota informada.
  void open(double bound);

  // Nó saiu da árvore; bound deve ser o mesmo valor passado em open().
  void close(double bound);

  // Nova solução incumbente; a próxima linha sai na hora, marcada com ✱.
  void incumbent(double value);

  // Conta um nó processado e imprime sua linha. Deve ser chamado uma vez por nó.
  // extras segue a ordem de extraColumns.
  void node(Cell objective, std::vector<Cell> const &extras = {});

  // Linha final (omitida se a linha do último nó já foi impressa) e rodapé.
  void finish(std::vector<Cell> const &extras = {});

  // Número de nós processados (chamadas a node()).
  long nodes() const;

private:
  size_t extraCount;
  ProgressTable table;
  std::multiset<double> openBounds;
  Cell bestInteger;
  bool pendingIncumbent = false;
  long nodeCount = 0;
  bool lastNodePrinted = false;

  bool print(Cell objective, std::vector<Cell> const &extras, bool force);
};
