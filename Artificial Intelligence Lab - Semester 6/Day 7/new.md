# Project Specification: Real-Time Pathfinding Algorithms for GAMA Simulation

## 1. Overview

This document outlines five distinct pathfinding algorithms selected for comparative analysis in the GAMA simulation platform. The objective is to evaluate agent performance in a **partially observable environment** (e.g., a robot discovering obstacles in real-time) based on path optimality, computational efficiency, and memory usage.

---

## 2. Selected Algorithms

### A. D* Lite (Dynamic A* Lite)

**Category:** Incremental Heuristic Search

- **Mechanism:** An incremental version of A\* that searches backwards from the goal to the start. When the agent discovers a new obstacle, it does not replan from scratch. Instead, it only updates the "g-values" (cost-so-far) of the nodes affected by the change and repairs the path locally.
- **Behavior:** The agent moves deliberately. When blocked, it pauses briefly to "repair" its map, then continues.
- **Best For:** Environments where the map changes dynamically but the goal is static.
- **GAMA Implementation Note:** Requires a grid topology where edge weights can be updated dynamically (cost = infinity for obstacles).

### B. LRTA* / RTA* (Learning Real-Time A\*)

**Category:** Real-Time Heuristic Search

- **Mechanism:**
  - **LRTA\*:** The agent updates its heuristic $H(s)$ to the best possible value from neighbors ($\min[cost + H(s')]$). Iterations improve path optimality.
  - **RTA\*:** A more aggressive learner that updates $H(s)$ to the _second-best_ $f$-value among neighbors. This forces exploration and prevents getting stuck in dead ends.
- **Behavior:** The agent may appear to "wobble" or backtrack initially as it learns the dead ends. Over repeated trials, it converges on the optimal path.
- **Best For:** Agents with limited CPU time per cycle who need to react instantly.
- **GAMA Implementation Note:** Requires agents to have a memory attribute to store updated H-values for the grid cells they visit.

### C. RRT\* (Rapidly-exploring Random Trees - Star)

**Category:** Sampling-based Probabilistic Search

- **Mechanism:** The agent builds a tree of valid paths by randomly sampling points in the space and connecting them to the nearest existing node. The "\*" variant includes a "rewiring" step: if a new point offers a shorter path to existing nodes, the tree is updated to use that shorter path.
- **Behavior:** The path may look jagged or erratic. It excels in high-dimensional or continuous spaces where grids are inefficient.
- **Best For:** Large, complex environments or sparse maps where A\* would be too slow.

### D. Bug 2 Algorithm

**Category:** Sensor-based / Boundary Following

- **Mechanism:**
  1.  Calculates a straight line ("M-line") from Start to Goal.
  2.  Moves along the M-line.
  3.  If an obstacle is hit, it circumnavigates the obstacle perimeter (wall-following).
  4.  It leaves the wall only when it crosses the M-line again at a point closer to the goal.
- **Behavior:** "Robot-like" and mechanical. It hugs walls tightly.
- **Best For:** Extremely low-memory agents with only contact/proximity sensors.

---

## 3. Comparative Matrix

| Algorithm            | Computation (CPU)             | Memory Usage             | Path Quality                  | Completeness                      |
| :------------------- | :---------------------------- | :----------------------- | :---------------------------- | :-------------------------------- |
| **D\* Lite**         | High (Initial) / Low (Update) | High (Stores full map)   | Optimal                       | Guaranteed                        |
| **LRTA\***           | Very Low (Constant time)      | Medium (Learns H-values) | Sub-optimal (initially)       | Guaranteed (eventually)           |
| **Potential Fields** | Extremely Low                 | None (Reactive)          | Smooth / Sub-optimal          | **Not Guaranteed** (Local Minima) |
| **RRT\***            | Medium (Adjustable)           | Medium (Tree structure)  | Good (Asymptotically optimal) | Probabilistically Complete        |
| **Bug 2**            | Negligible                    | Very Low                 | Poor (Long paths)             | Guaranteed (in 2D)                |

---

## 4. Suggested GAMA Experiment Metrics

To scientifically compare these in your simulation, log the following per tick/cycle:

1.  **`total_distance`**: The accumulation of `speed` per step. (Tests efficiency).
2.  **`computation_time`**: Use GAMA's profiling tools to measure the duration of the `reflex` block. (Tests real-time viability).
3.  **`success_rate`**: Percentage of runs where the agent reaches the goal before a timeout (e.g., 1000 steps).
4.  **`smoothness`**: The sum of changes in heading (angle) per step. (Important for realistic robot movement).
