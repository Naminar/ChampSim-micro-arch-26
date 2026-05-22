#include "gapLong.h"

bool gapLong::predict_branch(champsim::address ip)
{
  auto hash_pc = hash(ip);
  auto value = pht_table[hash_pc][global_bhr];
  
  return value.value() > (value.maximum / 2);
}

void gapLong::last_branch_result(champsim::address ip, champsim::address branch_target, bool taken, uint8_t branch_type)
{
  auto hash_pc = hash(ip);

  pht_table[hash_pc][global_bhr] += taken ? 1 : -1;

  global_bhr = ((global_bhr << 1) | (taken ? 1 : 0)) & (PHT_SIZE - 1);
}