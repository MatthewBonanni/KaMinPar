/*******************************************************************************
 * Random initial bipartitioner that uses actual PRNG.
 *
 * @file:   initial_random_bipartitioner.cc
 * @author: Daniel Seemaier
 * @date:   21.09.2021
 ******************************************************************************/
#include "kaminpar-shm/initial_partitioning/bipartitioning/catalog.h"
#include "kaminpar-shm/initial_partitioning/bipartitioning/initial_flat_bipartitioner.h"
#include "kaminpar-shm/kaminpar.h"

#include "kaminpar-common/random.h"

namespace kaminpar::shm {

class InitialRandomBipartitioner : public InitialFlatBipartitioner {
public:
  InitialRandomBipartitioner() = default;

protected:
  void fill_bipartition() final;

  Random &_rand = Random::instance();
};

void InitialRandomBipartitioner::fill_bipartition() {
  for (const NodeID u : _graph->nodes()) {
    const std::size_t block = _rand.random_index(0, 2);

    if (_block_weights[block] + _graph->node_weight(u) <
        _p_ctx->perfectly_balanced_block_weight(block)) {
      set_block(u, block);
    } else {
      add_to_smaller_block(u);
    }
  }
}

constinit const InitialBipartitionerComponent random_component{
    InitialBipartitioningAlgorithm::RANDOM,
    "random",
    {component::Storage::CSR, component::MinimumWeights::UNSUPPORTED, false},
    &InitialPoolPartitionerContext::enable_random_bipartitioner,
    [](const InitialPoolPartitionerContext &) -> std::unique_ptr<InitialFlatBipartitioner> {
      return std::make_unique<InitialRandomBipartitioner>();
    }
};

} // namespace kaminpar::shm
