/*******************************************************************************
 * Label propagation clustering that only clusters node within a PE (i.e.,
 * ignores ghost nodes).
 *
 * @file:   local_lp_clusterer.h
 * @author: Daniel Seemaier
 * @date:   30.09.2021
 ******************************************************************************/
#pragma once

#include <memory>

#include "kaminpar-dist/coarsening/clusterer.h"
#include "kaminpar-dist/datastructures/distributed_graph.h"
#include "kaminpar-dist/dkaminpar.h"

namespace kaminpar::dist {

class LocalClusterer : public Clusterer {
public:
  // Owned vertices receive representatives in this rank's local numbering.
  virtual void cluster_local(StaticArray<NodeID> &clustering, const DistributedGraph &graph) = 0;
};

std::unique_ptr<LocalClusterer>
make_local_lp_clusterer(const LocalLabelPropagationCoarseningContext &config);

} // namespace kaminpar::dist
