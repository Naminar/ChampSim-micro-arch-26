#ifndef BRANCH_PAP_H
#define BRANCH_PAP_H

#include <array>
#include "address.h"
#include "modules.h"
#include "msl/fwcounter.h"

class pap : champsim::modules::branch_predictor
{
  static constexpr std::size_t HISTORY_LENGTH = 10;
  static constexpr std::size_t PHT_SIZE = 1 << HISTORY_LENGTH;
  
  static constexpr std::size_t TABLE_SIZE = 2048;
  static constexpr std::size_t PRIME = 2039;
  static constexpr std::size_t BITS = 2;

  [[nodiscard]] static constexpr auto hash(champsim::address ip) { return ip.to<unsigned long>() % PRIME; }

  std::array<unsigned long, TABLE_SIZE> bhr_table{};

  std::array<std::array<champsim::msl::fwcounter<BITS>, PHT_SIZE>, TABLE_SIZE> pht_table{};

public:
  using branch_predictor::branch_predictor;

  bool predict_branch(champsim::address ip);
  void last_branch_result(champsim::address ip, champsim::address branch_target, bool taken, uint8_t branch_type);
};

#endif