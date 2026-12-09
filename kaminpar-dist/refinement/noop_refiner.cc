/*******************************************************************************
 * Pseudo-refiner that does nothing.
 *
 * @file:   noop_refiner.cc
 * @author: Daniel Seemaier
 * @date:   06.11.2021
 ******************************************************************************/
#include "kaminpar-dist/catalog.h"
#include "kaminpar-dist/context_io.h"
#include "kaminpar-dist/datastructures/distributed_partitioned_graph.h"
#include "kaminpar-dist/dkaminpar.h"
#include "kaminpar-dist/refinement/refiner.h"

namespace kaminpar::dist {

class NoopRefinerFactory : public GlobalRefinerFactory {
public:
  NoopRefinerFactory() = default;

  NoopRefinerFactory(const NoopRefinerFactory &) = delete;
  NoopRefinerFactory &operator=(const NoopRefinerFactory &) = delete;

  NoopRefinerFactory(NoopRefinerFactory &&) noexcept = default;
  NoopRefinerFactory &operator=(NoopRefinerFactory &&) = default;

  std::unique_ptr<GlobalRefiner>
  create(DistributedPartitionedGraph &p_graph, const PartitionContext &p_ctx) final;
};

class NoopRefiner : public GlobalRefiner {
public:
  NoopRefiner() = default;

  NoopRefiner(const NoopRefiner &) = delete;
  NoopRefiner &operator=(const NoopRefiner &) = delete;

  NoopRefiner(NoopRefiner &&) noexcept = default;
  NoopRefiner &operator=(NoopRefiner &&) = default;

  void initialize() final;
  bool refine() final;
};

std::unique_ptr<GlobalRefiner>
NoopRefinerFactory::create(DistributedPartitionedGraph &, const PartitionContext &) {
  return std::make_unique<NoopRefiner>();
}

void NoopRefiner::initialize() {}

bool NoopRefiner::refine() {
  return false;
}

constinit const RefinerComponent noop_component{
    RefinementAlgorithm::NOOP,
    "noop",
    {},
    {component::Storage::ANY, component::MinimumWeights::UNSUPPORTED, false},
    "Disable refinement",
    false,
    [](const Context &) -> std::unique_ptr<GlobalRefinerFactory> {
      return std::make_unique<NoopRefinerFactory>();
    }
};

} // namespace kaminpar::dist
