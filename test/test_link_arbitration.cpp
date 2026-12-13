/******************************************************************************
This source code is licensed under the MIT license found in the
LICENSE file in the root directory of this source tree.
*******************************************************************************/

#include <gtest/gtest.h>
#include "congestion_aware/Chunk.h"
#include "congestion_aware/Device.h"
#include "congestion_aware/Link.h"
#include <array>
#include <memory>
#include <vector>

namespace {

using namespace NetworkAnalytical;
using namespace NetworkAnalyticalCongestionAware;

struct Result {
    std::shared_ptr<EventQueue> queue;
    std::vector<EventTime> times;
};

void record(void* argument) {
    auto& result = *static_cast<Result*>(argument);
    result.times.push_back(result.queue->get_current_time());
}

std::array<std::vector<EventTime>, 2> run(bool round_robin, bool flow_metadata) {
    auto queue = std::make_shared<EventQueue>();
    Link::set_event_queue(queue);
    auto link = round_robin ? std::make_shared<Link>(40, 1000, Link::Arbitration::RoundRobin)
                           : std::make_shared<Link>(40, 1000);
    auto source = std::make_shared<Device>(0);
    auto destination = std::make_shared<Device>(1);
    std::array<Result, 2> results{{{queue, {}}, {queue, {}}}};
    for (auto& result : results) {
        auto flow = flow_metadata ? std::make_shared<Chunk::Flow>() : nullptr;
        for (int i = 0; i < 3; ++i) {
            link->send(std::make_unique<Chunk>(4096, Route{source, destination},
                                              record, &result, flow));
        }
    }
    while (!queue->finished()) {
        queue->proceed();
    }
    return {results[0].times, results[1].times};
}

const std::array<std::vector<EventTime>, 2> fifo{{{1095, 1190, 1285}, {1380, 1475, 1570}}};
const std::array<std::vector<EventTime>, 2> round_robin{{{1095, 1285, 1475}, {1190, 1380, 1570}}};

TEST(LinkArbitration, DefaultFifo) { EXPECT_EQ(run(false, false), fifo); }
TEST(LinkArbitration, FifoIgnoresFlowMetadata) { EXPECT_EQ(run(false, true), fifo); }
TEST(LinkArbitration, UnmarkedRoundRobinRetainsFifo) { EXPECT_EQ(run(true, false), fifo); }
TEST(LinkArbitration, MarkedRoundRobinAlternatesFlows) { EXPECT_EQ(run(true, true), round_robin); }

}  // namespace
