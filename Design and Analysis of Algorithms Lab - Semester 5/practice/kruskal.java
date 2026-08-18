import java.util.*;

class Kruskal {
    static class Edge {
        int u, v, w;
        Edge(int u, int v, int w) { this.u = u; this.v = v; this.w = w; }
    }
    
    static class DSU {
        int[] p;
        DSU(int n) { p = new int[n]; for(int i=0; i<n; i++) p[i]=i; }
        int find(int x) { return p[x]==x ? x : (p[x]=find(p[x])); }
        boolean union(int x, int y) {
            int rx=find(x), ry=find(y);
            if(rx==ry) return false;
            p[rx]=ry; return true;
        }
    }
    
    public static void main(String[] args) {
        int V = 4;
        List<Edge> edges = Arrays.asList(
            new Edge(0,1,10), new Edge(0,2,6), new Edge(0,3,5),
            new Edge(1,3,15), new Edge(2,3,4)
        );
        
        edges.sort(Comparator.comparingInt(e -> e.w));
        
        DSU dsu = new DSU(V);
        List<Edge> mst = new ArrayList<>();
        int total = 0;
        
        for(Edge e : edges) {
            if(dsu.union(e.u, e.v)) {
                mst.add(e);
                total += e.w;
                if(mst.size() == V-1) break;
            }
        }
        
        System.out.println("MST Edges:");
        mst.forEach(e -> System.out.println(e.u + "-" + e.v + ":" + e.w));
        System.out.println("Total weight: " + total);
    }
}
