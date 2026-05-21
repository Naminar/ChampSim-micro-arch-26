#include "plru.h"
#include <cassert>

plru::plru(CACHE* cache) : plru(cache, cache->NUM_SET, cache->NUM_WAY) {}

plru::plru(CACHE* cache, long sets, long ways) : replacement(cache), NUM_SET(sets), NUM_WAY(ways)
{
  assert((NUM_WAY & (NUM_WAY - 1)) == 0 && NUM_WAY > 1);

  p_lru_tree.assign(NUM_SET, std::vector<uint8_t>(NUM_WAY - 1, 0));
}

long plru::find_victim(uint32_t triggering_cpu, uint64_t instr_id, long set, const champsim::cache_block* current_set, champsim::address ip,
                       champsim::address full_addr, access_type type)
{
  long index = 0;

  while (index < NUM_WAY - 1) {
    if (p_lru_tree[set][index] == 0) {
      index = 2 * index + 1;
    } else {
      index = 2 * index + 2;
    }
  }

  return index - (NUM_WAY - 1);
}

void plru::touch(long set, long way)
{
  long leaf_index = (NUM_WAY - 1) + way;

  while (leaf_index > 0) {
    long parent_index = (leaf_index - 1) / 2;

    if (leaf_index == 2 * parent_index + 1) {
        p_lru_tree[set][parent_index] = 1;
    } else {
        p_lru_tree[set][parent_index] = 0;
    }

    leaf_index = parent_index;
  }
}

void plru::replacement_cache_fill(uint32_t triggering_cpu, long set, long way, champsim::address full_addr, champsim::address ip, champsim::address victim_addr,
                                 access_type type)
{
  touch(set, way);
}

void plru::update_replacement_state(uint32_t triggering_cpu, long set, long way,
                                    champsim::address full_addr, champsim::address ip,
                                    champsim::address victim_addr, access_type type, uint8_t hit)
{ 
  // Skip this for writeback hits
  if (hit && access_type{type} != access_type::WRITE)
    touch(set, way);
}