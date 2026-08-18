import math as m, random as r

class N:
    def __init__(self, s, p=None):
        self.s, self.p, self.c = s, p, []
        self.x, self.t, self.n, self.v = False, False, 0, 0.0

    def ucb(self, ec=1.414):
        return float('inf') if not self.n else (self.v/self.n) + ec * m.sqrt(m.log(self.p.n)/self.n)

class MCTS:
    def __init__(self, g, e, mi=10, mg=3, md=1, ec=1.414):
        self.g, self.e, self.mi, self.mg, self.md, self.ec = g, e, mi, mg, md, ec

    def search(self, p, rt=False):
        root = N(p)
        for _ in range(self.mi):
            n = root
            
            # 1. Select
            while n.c and not n.t: 
                n = max(n.c, key=lambda c: c.ucb(self.ec))
            
            # 2. Expand
            if not n.t and not n.x:
                n.c = [N(s, n) for s in self.g(n.s, n=self.mg)]
                n.x = True
                if n.c: n = r.choice(n.c)
            
            # 3. Rollout
            s, d, v = n.s, False, 0.0
            for _ in range(self.md):
                v, d = self.e(s)
                if d: break
                nxt = self.g(s, n=1)
                if not nxt: break
                s = nxt[0]
            n.t = d
            
            # 4. Backpropagate
            while n: 
                n.n += 1; n.v += v; n = n.p

        # Extract best path
        n, path = root, []
        while n:
            path.append(n.s)
            if not n.c: break
            n = max(n.c, key=lambda c: (c.v/c.n if c.n else -float("inf"), c.n))
        
        return (path, root) if rt else path

    def stats(self, root):
        return sorted([{"s": c.s, "n": c.n, "v": c.v, "avg": c.v/c.n if c.n else 0, "t": c.t} 
                       for c in root.c], key=lambda x: (x["avg"], x["n"]), reverse=True)