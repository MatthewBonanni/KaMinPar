/**
 * @file kaminpar-shm/initial_partitioning/refinement/initial_twoway_flow_refiner.cc
 * @brief Applies two-way flow refinement to the initial bipartition.
 */
#include "kaminpar-shm/datastructures/csr_graph.h"
#include "kaminpar-shm/datastructures/partitioned_graph.h"
#include "kaminpar-shm/initial_partitioning/refinement/catalog.h"
#include "kaminpar-shm/initial_partitioning/refinement/initial_refiner.h"
#include "kaminpar-shm/kaminpar.h"
#include "kaminpar-shm/refinement/flow/twoway_flow_refiner.h"

namespace kaminpar::shm {

class InitialTwowayFlowRefiner : public InitialRefiner {
public:
  explicit InitialTwowayFlowRefiner(const TwowayFlowRefinementContext &f_ctx);

  void init(const CSRGraph &graph) final;

  bool refine(PartitionedGraph &p_graph, const PartitionContext &p_ctx) final;

private:
  ParallelContext _par_ctx;
  TwowayFlowRefiner _refiner;

  const CSRGraph *_graph;
};

InitialTwowayFlowRefiner::InitialTwowayFlowRefiner(const TwowayFlowRefinementContext &f_ctx)
    : _par_ctx(1),
      _refiner(_par_ctx, f_ctx) {
  KASSERT(f_ctx.run_sequentially);
  KASSERT(!f_ctx.scheduler.parallel);
}

void InitialTwowayFlowRefiner::init(const CSRGraph &graph) {
  _graph = &graph;
}

bool InitialTwowayFlowRefiner::refine(PartitionedGraph &p_graph, const PartitionContext &p_ctx) {
  return _refiner.refine(p_graph, *_graph, p_ctx);
}

constinit const InitialRefinerComponent initial_twoway_flow_component{
    InitialRefinementAlgorithm::TWOWAY_FLOW,
    "twoway-flow",
    {component::Storage::CSR, component::MinimumWeights::SUPPORTED, false},
    [](const InitialRefinementContext &config) -> std::unique_ptr<InitialRefiner> {
      return std::make_unique<InitialTwowayFlowRefiner>(config.twoway_flow);
    },
};

} // namespace kaminpar::shm
