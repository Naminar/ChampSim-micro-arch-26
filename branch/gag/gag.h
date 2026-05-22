#ifndef BRANCH_GAG_H
#define BRANCH_GAG_H

#include <vector>
#include "address.h"
#include "modules.h"
#include "msl/fwcounter.h"

class gag : champsim::modules::branch_predictor
{
  static constexpr std::size_t HISTORY_LENGTH = 14;
  static constexpr std::size_t PHT_SIZE = 1 << HISTORY_LENGTH;
  static constexpr std::size_t BITS = 2;

  unsigned long global_bhr = 0;
  
  std::vector<champsim::msl::fwcounter<BITS>> pht_table = 
      std::vector<champsim::msl::fwcounter<BITS>>(PHT_SIZE);

public:
  using branch_predictor::branch_predictor;

  bool predict_branch(champsim::address ip);
  void last_branch_result(champsim::address ip, champsim::address branch_target, bool taken, uint8_t branch_type);
};

#endif