import math
import random
from dataclasses import dataclass, field
from typing import List, Optional


@dataclass
class MCTSNode:
    txt: str
    par: Optional["MCTSNode"] = None
    kids: List["MCTSNode"] = field(default_factory=list)
    exp: bool = False
    n: int = 0
    v: float = 0.0
    done: bool = False

    def get_ucb_score(self, exploration_constant=1.414):
        if self.n == 0:
            return float("inf")
        return (self.v / self.n) + exploration_constant * math.sqrt(
            math.log(self.par.n) / self.n
        )


class MCTSSolver:
    def __init__(
        self,
        llm_generate_fn,
        llm_evaluate_fn,
        max_iterations=10,
        max_generations_per_node=3,
        max_rollout_depth=1,
        exploration_constant=1.414,
    ):
        self.gen = llm_generate_fn
        self.eval = llm_evaluate_fn
        self.mi = max_iterations
        self.ng = max_generations_per_node
        self.rd = max_rollout_depth
        self.ec = exploration_constant

        # Backward-compatible aliases for existing dependent code.
        self.generate = self.gen
        self.evaluate = self.eval
        self.max_iter = self.mi
        self.num_gen = self.ng
        self.rollout_depth = self.rd
        self.explore_c = self.ec
        self.max_iterations = self.mi
        self.num_generations = self.ng
        self.max_rollout_depth = self.rd
        self.exploration_constant = self.ec

    def search(self, initial_prompt, return_tree=False):
        r = MCTSNode(txt=initial_prompt)
        for i in range(self.mi):
            print(f"\n--- MCTS Iteration {i + 1}/{self.mi} ---")
            n = self.select(r)
            if not n.done:
                n = self.expand(n) or n
            rew, done = self.rollout(n)
            n.done = done
            self.backpropagate(n, rew)
        p = self.get_best_path(r)
        return (p, r) if return_tree else p

    def select(self, node):
        while node.kids and not node.done:
            node = max(
                node.kids,
                key=lambda c: c.get_ucb_score(self.ec),
            )
        return node

    def expand(self, node):
        if node.exp:
            return None
        print("Expanding node...")
        outs = self.gen(node.txt, n=self.ng)
        node.kids.extend(MCTSNode(txt=s, par=node) for s in outs)
        node.exp = True
        return random.choice(node.kids) if node.kids else None

    def rollout(self, node):
        cur, done, rew = node.txt, False, 0.0
        for _ in range(self.rd):
            rew, done = self.eval(cur)
            if done:
                break
            nxt = self.gen(cur, n=1)
            if not nxt:
                break
            cur = nxt[0]
        return rew, done

    def backpropagate(self, node, reward):
        while node is not None:
            node.n += 1
            node.v += reward
            node = node.par

    def get_best_path(self, root):
        p, n = [], root
        while n:
            p.append(n.txt)
            if not n.kids:
                break
            n = max(
                n.kids,
                key=lambda c: (
                    (c.v / c.n) if c.n else float("-inf"),
                    c.n,
                ),
            )
        return p

    def get_root_child_stats(self, root):
        stats = [
            {
                "state_text": c.txt,
                "visits": c.n,
                "total_value": c.v,
                "average_value": (c.v / c.n) if c.n else 0.0,
                "is_terminal": c.done,
            }
            for c in root.kids
        ]
        stats.sort(key=lambda row: (row["average_value"], row["visits"]), reverse=True)
        return stats
