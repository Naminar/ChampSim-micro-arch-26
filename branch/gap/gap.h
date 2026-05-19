#ifndef BRANCH_GAP_H
#define BRANCH_GAP_H

#include <array>
#include "address.h"
#include "modules.h"
#include "msl/fwcounter.h"

class gap : champsim::modules::branch_predictor
{
  static constexpr std::size_t HISTORY_LENGTH = 10;
  static constexpr std::size_t PHT_SIZE = 1 << HISTORY_LENGTH;
  
  static constexpr std::size_t TABLE_SIZE = 2048;
  static constexpr std::size_t PRIME = 2039;
  static constexpr std::size_t BITS = 2;

  [[nodiscard]] static constexpr auto hash(champsim::address ip) { return ip.to<unsigned long>() % PRIME; }

  unsigned long global_bhr = 0;

  std::array<std::array<champsim::msl::fwcounter<BITS>, PHT_SIZE>, TABLE_SIZE> pht_table{};

public:
  using branch_predictor::branch_predictor;

  bool predict_branch(champsim::address ip);
  void last_branch_result(champsim::address ip, champsim::address branch_target, bool taken, uint8_t branch_type);
};

#endif