#include "papLong.h"

bool papLong::predict_branch(champsim::address ip)
{
  auto hash_pc = hash(ip);
  // using (PHT_SIZE - 1) for safaty if bhr was not init. yet. 
  auto bhr = bhr_table[hash_pc] & (PHT_SIZE - 1);
  auto value = pht_table[hash_pc][bhr];
  
  return value.value() > (value.maximum / 2);
}

void papLong::last_branch_result(champsim::address ip, champsim::address branch_target, bool taken, uint8_t branch_type)
{
  auto hash_pc = hash(ip);
  auto bhr = bhr_table[hash_pc] & (PHT_SIZE - 1);

  pht_table[hash_pc][bhr] += taken ? 1 : -1;

  bhr_table[hash_pc] = ((bhr << 1) | (taken ? 1 : 0)) & (PHT_SIZE - 1);
}