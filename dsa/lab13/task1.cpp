#include <iostream>
#include <string>
using namespace std;

const int INF = 1000000000;

struct Edge {
    int u, v, w;
};

// one entry in a vertex's adjacency list
struct AdjNode {
    int v, w;
    AdjNode* next;
    AdjNode(int to, int weight) {
        v = to;
        w = weight;
        next = nullptr;
    }
};

struct Graph {
    int n, e;
    AdjNode** head;
    AdjNode** tail;   // keeps neighbours in the order the edges were entered
    Edge* edges;      // Kruskal needs the plain edge list as well

    Graph(int vertices, int maxEdges) {
        n = vertices;
        e = 0;
        head = new AdjNode*[n];
        tail = new AdjNode*[n];
        edges = new Edge[maxEdges];
        for (int i = 0; i < n; i++) {
            head[i] = nullptr;
            tail[i] = nullptr;
        }
    }

    void addTo(int u, int v, int w) {
        AdjNode* a = new AdjNode(v, w);
        if (head[u] == nullptr)
            head[u] = a;
        else
            tail[u]->next = a;
        tail[u] = a;
    }

    // undirected, so the edge goes in both lists
    void addEdge(int u, int v, int w) {
        addTo(u, v, w);
        if (u != v)
            addTo(v, u, w);
        edges[e].u = u;
        edges[e].v = v;
        edges[e].w = w;
        e++;
    }

    void print() {
        cout << "Adjacency list (neighbour, weight):" << endl;
        for (int i = 0; i < n; i++) {
            cout << "  " << i << " ->";
            for (AdjNode* a = head[i]; a != nullptr; a = a->next)
                cout << " (" << a->v << ", " << a->w << ")";
            cout << endl;
        }
    }

    // grows the tree from vertex 0, each step adds the cheapest edge leaving the tree
    // returns how many edges were picked, -1 if the graph is not connected
    int prim(Edge* mst, int& cost) {
        int* key = new int[n];
        int* parent = new int[n];
        bool* inTree = new bool[n];
        for (int i = 0; i < n; i++) {
            key[i] = INF;
            parent[i] = -1;
            inTree[i] = false;
        }
        key[0] = 0;
        cost = 0;
        int count = 0;
        cout << "Prim's Algorithm (start vertex 0):" << endl;
        for (int step = 0; step < n; step++) {
            int u = -1;
            for (int i = 0; i < n; i++)
                if (!inTree[i] && (u == -1 || key[i] < key[u]))
                    u = i;
            if (key[u] == INF) {
                cout << "  vertex " << u << " cannot be reached, graph is not connected" << endl;
                delete[] key;
                delete[] parent;
                delete[] inTree;
                return -1;
            }
            inTree[u] = true;
            if (parent[u] != -1) {
                mst[count].u = parent[u];
                mst[count].v = u;
                mst[count].w = key[u];
                count++;
                cost += key[u];
                cout << "  Edge " << count << ": " << parent[u] << " - " << u << "  (weight " << key[u] << ")" << endl;
            }
            for (AdjNode* a = head[u]; a != nullptr; a = a->next)
                if (!inTree[a->v] && a->w < key[a->v]) {
                    key[a->v] = a->w;
                    parent[a->v] = u;
                }
        }
        cout << "  Total MST cost (Prim): " << cost << endl;
        delete[] key;
        delete[] parent;
        delete[] inTree;
        return count;
    }

    int kruskal(Edge* mst, int& cost) {
        // copy the edges and insertion sort them by weight, ties keep input order
        Edge* sorted = new Edge[e];
        for (int i = 0; i < e; i++)
            sorted[i] = edges[i];
        for (int i = 1; i < e; i++) {
            Edge key = sorted[i];
            int j = i - 1;
            while (j >= 0 && sorted[j].w > key.w) {
                sorted[j + 1] = sorted[j];
                j--;
            }
            sorted[j + 1] = key;
        }

        int* parent = new int[n];   // disjoint sets, a root points to itself
        for (int i = 0; i < n; i++)
            parent[i] = i;

        cost = 0;
        int count = 0;
        cout << "Kruskal's Algorithm (edges in the order chosen):" << endl;
        for (int i = 0; i < e && count < n - 1; i++) {
            int a = find(parent, sorted[i].u);
            int b = find(parent, sorted[i].v);
            if (a == b) {
                cout << "  skip " << sorted[i].u << " - " << sorted[i].v << "  (weight " << sorted[i].w << ", makes a cycle)" << endl;
                continue;
            }
            parent[a] = b;
            mst[count++] = sorted[i];
            cost += sorted[i].w;
            cout << "  Edge " << count << ": " << sorted[i].u << " - " << sorted[i].v << "  (weight " << sorted[i].w << ")" << endl;
        }
        delete[] sorted;
        delete[] parent;
        if (count != n - 1) {
            cout << "  only " << count << " edges found, graph is not connected" << endl;
            return -1;
        }
        cout << "  Total MST cost (Kruskal): " << cost << endl;
        return count;
    }

    int find(int* parent, int x) {
        int root = x;
        while (parent[root] != root)
            root = parent[root];
        while (parent[x] != root) {   // path compression
            int next = parent[x];
            parent[x] = root;
            x = next;
        }
        return root;
    }
};

bool sameEdge(Edge a, Edge b) {
    return a.w == b.w && ((a.u == b.u && a.v == b.v) || (a.u == b.v && a.v == b.u));
}

// both trees have n-1 edges, so they are the same set if every Prim edge is in Kruskal's tree
bool sameEdgeSet(Edge* p, Edge* k, int m) {
    bool* used = new bool[m];
    for (int i = 0; i < m; i++)
        used[i] = false;
    bool same = true;
    for (int i = 0; i < m && same; i++) {
        bool found = false;
        for (int j = 0; j < m && !found; j++)
            if (!used[j] && sameEdge(p[i], k[j])) {
                used[j] = true;
                found = true;
            }
        if (!found) {
            cout << "  Prim edge " << p[i].u << " - " << p[i].v << " (" << p[i].w << ") is not in Kruskal's tree" << endl;
            same = false;
        }
    }
    delete[] used;
    return same;
}

int main() {
    int n, e;
    cout << "Enter number of vertices N: ";
    if (!(cin >> n) || n <= 0)
        return 1;
    cout << "Enter number of edges E: ";
    if (!(cin >> e) || e < 0)
        return 1;
    Graph g(n, e);
    cout << "Enter " << e << " edges as u v weight:" << endl;
    for (int i = 0; i < e; i++) {
        int u, v, w;
        if (!(cin >> u >> v >> w))
            return 1;
        if (u < 0 || u >= n || v < 0 || v >= n || w < 0) {
            cout << "Invalid edge, vertices must be 0 to " << n - 1 << " and weight >= 0, enter it again" << endl;
            i--;
            continue;
        }
        g.addEdge(u, v, w);
    }
    cout << endl;
    g.print();
    cout << endl;

    Edge* primTree = new Edge[n];
    Edge* kruskalTree = new Edge[n];
    int primCost, kruskalCost;
    int pc = g.prim(primTree, primCost);
    cout << endl;
    int kc = g.kruskal(kruskalTree, kruskalCost);
    cout << endl;
    if (pc < 0 || kc < 0) {
        cout << "No spanning tree exists because the graph is not connected" << endl;
        return 0;
    }

    cout << "Comparison:" << endl;
    if (primCost == kruskalCost)
        cout << "  MST cost is the SAME for both algorithms (" << primCost << ")" << endl;
    else
        cout << "  MST cost is DIFFERENT: Prim " << primCost << ", Kruskal " << kruskalCost << endl;
    if (sameEdgeSet(primTree, kruskalTree, pc))
        cout << "  Edge sets are IDENTICAL (only the order of selection differs)" << endl;
    else
        cout << "  Edge sets are DIFFERENT, but both are valid MSTs with the same cost" << endl;
    return 0;
}
