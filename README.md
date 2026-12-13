# astra-network-analytical

## Overview
Analytical network simulator models communications over multi-dimensional topologies through analytical equations. Currently, two variations of analytical network simulation are supported.
- `congestion_unaware` analytical network simulator
- `congestion_aware` analytical network simulator

This simulator is developed as a part of the [ASTRA-sim](https://github.com/astra-sim/astra-sim) project, thereby the analytical network simulator can naturally be used as the network modeling backend of the ASTRA-sim simulator.

## Build Status
| main branch | macOS | Ubuntu |
|:---:|:---:|:---:|
| congestion_unaware | [![build](https://github.com/astra-sim/astra-network-analytical/actions/workflows/test_congestion_unaware_macos.yml/badge.svg?branch=main)](https://github.com/astra-sim/astra-network-analytical/actions/workflows/test_congestion_unaware_macos.yml) | [![build](https://github.com/astra-sim/astra-network-analytical/actions/workflows/test_congestion_unaware_ubuntu.yml/badge.svg?branch=main)](https://github.com/astra-sim/astra-network-analytical/actions/workflows/test_congestion_unaware_ubuntu.yml) |
| congestion_aware | [![build](https://github.com/astra-sim/astra-network-analytical/actions/workflows/test_congestion_aware_macos.yml/badge.svg?branch=main)](https://github.com/astra-sim/astra-network-analytical/actions/workflows/test_congestion_aware_macos.yml) | [![build](https://github.com/astra-sim/astra-network-analytical/actions/workflows/test_congestion_aware_ubuntu.yml/badge.svg?branch=main)](https://github.com/astra-sim/astra-network-analytical/actions/workflows/test_congestion_aware_ubuntu.yml) |

## Formatting
| main branch | format |
|:---:|:---:|
| format | [![format](https://github.com/astra-sim/astra-network-analytical/actions/workflows/check-clang-format.yml/badge.svg?branch=main)](https://github.com/astra-sim/astra-network-analytical/actions/workflows/check-clang-format.yml) |

## Documentation

Congestion-aware Links delegate pending work to `PendingChunks`. FIFO remains
the default and does not allocate message-group queues. Chunks can share an
opaque Flow for optional round-robin arbitration; serialization, propagation
and occupancy retain the original Link lifecycle.

Run the native topology and queue compatibility tests from the repository root:

```bash
cmake -S test -B test/build -DBUILDTARGET=congestion_aware
cmake --build test/build -j2
ctest --test-dir test/build --output-on-failure
```

- [Analytical Network Simulator Documentation](https://astra-sim.github.io/astra-network-analytical-docs/index.html)
- [ASTRA-sim Documentation](https://astra-sim.github.io/astra-sim-docs/index.html)

## References
- [ASTRA-sim website](https://astra-sim.github.io)
- [ASTRA-sim2.0 paper](https://arxiv.org/abs/2303.14006)
