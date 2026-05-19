#include "gag.h"

bool gag::predict_branch(champsim::address ip)
{
  auto value = pht_table[global_bhr];
  return value.value() > (value.maximum / 2);
}

void gag::last_branch_result(champsim::address ip, champsim::address branch_target, bool taken, uint8_t branch_type)
{
  pht_table[global_bhr] += taken ? 1 : -1;

  global_bhr = ((global_bhr << 1) | (taken ? 1 : 0)) & (PHT_SIZE - 1);
}