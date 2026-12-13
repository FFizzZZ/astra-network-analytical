/******************************************************************************
This source code is licensed under the MIT license found in the
LICENSE file in the root directory of this source tree.
*******************************************************************************/

#pragma once

#include "congestion_aware/Chunk.h"
#include <deque>
#include <list>
#include <memory>
#include <unordered_map>

namespace NetworkAnalyticalCongestionAware {

/** Pending work selection; Link retains occupancy and all transmission events. */
class PendingChunks {
  public:
    enum class Arbitration { Fifo, RoundRobin };

    explicit PendingChunks(Arbitration arbitration = Arbitration::Fifo) noexcept
        : round_robin(arbitration == Arbitration::RoundRobin ? std::make_unique<RoundRobin>() : nullptr) {}

    void push(std::unique_ptr<Chunk> chunk) noexcept {
        if (!round_robin) {
            fifo.push_back(std::move(chunk));
            return;
        }
        auto& pieces = round_robin->flows[chunk->flow_id()];
        if (pieces.empty()) {
            round_robin->ready.push_back(chunk->flow_id());
        }
        pieces.push_back(std::move(chunk));
    }

    std::unique_ptr<Chunk> pop() noexcept {
        if (!round_robin) {
            auto chunk = std::move(fifo.front());
            fifo.pop_front();
            return chunk;
        }
        auto& ready = round_robin->ready;
        if (ready.size() > 1 && ready.front() == round_robin->last_flow) {
            ready.push_back(ready.front());
            ready.pop_front();
        }
        auto flow = ready.front();
        ready.pop_front();
        auto& pieces = round_robin->flows.at(flow);
        auto chunk = std::move(pieces.front());
        pieces.pop_front();
        if (pieces.empty()) {
            round_robin->flows.erase(flow);
        } else {
            ready.push_back(flow);
        }
        return chunk;
    }

    [[nodiscard]] bool empty() const noexcept {
        return fifo.empty() && (!round_robin || round_robin->ready.empty());
    }

    void started(const std::shared_ptr<Chunk::Flow>& flow) noexcept {
        if (round_robin) {
            round_robin->last_flow = flow;
        }
    }

  private:
    struct RoundRobin {
        std::shared_ptr<Chunk::Flow> last_flow;
        std::deque<std::shared_ptr<Chunk::Flow>> ready;
        std::unordered_map<std::shared_ptr<Chunk::Flow>, std::deque<std::unique_ptr<Chunk>>> flows;
    };
    std::list<std::unique_ptr<Chunk>> fifo;
    std::unique_ptr<RoundRobin> round_robin;
};

}  // namespace NetworkAnalyticalCongestionAware
