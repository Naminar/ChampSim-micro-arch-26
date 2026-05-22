#ifndef BRANCH_PAP_LONG_H
#define BRANCH_PAP_LONG_H

#include <vector>
#include "address.h"
#include "modules.h"
#include "msl/fwcounter.h"

class papLong : champsim::modules::branch_predictor
{
  static constexpr std::size_t HISTORY_LENGTH = 10;
  static constexpr std::size_t PHT_SIZE = 1 << HISTORY_LENGTH;
  
  static constexpr std::size_t TABLE_SIZE = 17;
  static constexpr std::size_t PRIME = 17;
  static constexpr std::size_t BITS = 2;

  [[nodiscard]] static constexpr auto hash(champsim::address ip) { return ip.to<unsigned long>() % PRIME; }

  std::vector<unsigned long> bhr_table = std::vector<unsigned long>(TABLE_SIZE, 0);

  std::vector<std::vector<champsim::msl::fwcounter<BITS>>> pht_table = 
      std::vector<std::vector<champsim::msl::fwcounter<BITS>>>(TABLE_SIZE, std::vector<champsim::msl::fwcounter<BITS>>(PHT_SIZE));

public:
  using branch_predictor::branch_predictor;

  bool predict_branch(champsim::address ip);
  void last_branch_result(champsim::address ip, champsim::address branch_target, bool taken, uint8_t branch_type);
};

#endif