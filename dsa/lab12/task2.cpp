#include <iostream>
#include <string>
using namespace std;

// one entry in a vertex's adjacency list
struct AdjNode {
    int v;
    AdjNode* next;
    AdjNode(int x) {
        v = x;
        next = nullptr;
    }
};

struct Graph {
    int n;
    AdjNode** head;   // head[i] = list of neighbours of vertex i
    AdjNode** tail;   // keeps neighbours in the order the edges were entered

    Graph(int vertices) {
        n = vertices;
        head = new AdjNode*[n];
        tail = new AdjNode*[n];
        for (int i = 0; i < n; i++) {
            head[i] = nullptr;
            tail[i] = nullptr;
        }
    }

    void addTo(int u, int v) {
        AdjNode* a = new AdjNode(v);
        if (head[u] == nullptr)
            head[u] = a;
        else
            tail[u]->next = a;
        tail[u] = a;
    }

    // undirected, so the edge goes in both lists
    void addEdge(int u, int v) {
        addTo(u, v);
        if (u != v)
            addTo(v, u);
    }

    void print() {
        cout << "Adjacency list:" << endl;
        for (int i = 0; i < n; i++) {
            cout << "  " << i << " ->";
            for (AdjNode* a = head[i]; a != nullptr; a = a->next)
                cout << " " << a->v;
            cout << endl;
        }
    }

    void bfs(int s) {
        bool* visited = new bool[n];
        int* q = new int[n];   // array queue, every vertex enters at most once
        for (int i = 0; i < n; i++)
            visited[i] = false;
        int front = 0, rear = 0;
        q[rear++] = s;
        visited[s] = true;
        cout << "BFS from " << s << ":";
        while (front < rear) {
            int u = q[front++];
            cout << " " << u;
            for (AdjNode* a = head[u]; a != nullptr; a = a->next)
                if (!visited[a->v]) {
                    visited[a->v] = true;
                    q[rear++] = a->v;
                }
        }
        cout << endl;
        delete[] visited;
        delete[] q;
    }

    void dfsVisit(int u, bool visited[]) {
        visited[u] = true;
        cout << " " << u;
        for (AdjNode* a = head[u]; a != nullptr; a = a->next)
            if (!visited[a->v])
                dfsVisit(a->v, visited);
    }

    void dfs(int s) {
        bool* visited = new bool[n];
        for (int i = 0; i < n; i++)
            visited[i] = false;
        cout << "DFS from " << s << ":";
        dfsVisit(s, visited);
        cout << endl;
        delete[] visited;
    }

    // DFS cycle check: reaching an already visited vertex that is not the
    // one we came from means there is a second path back, i.e. a cycle
    bool cycleFrom(int u, int parent, bool visited[]) {
        visited[u] = true;
        bool skippedParent = false;   // skip the parent edge once, so a repeated edge u-v still counts
        for (AdjNode* a = head[u]; a != nullptr; a = a->next) {
            if (a->v == parent && !skippedParent) {
                skippedParent = true;
                continue;
            }
            if (visited[a->v])
                return true;
            if (cycleFrom(a->v, u, visited))
                return true;
        }
        return false;
    }

    // starts a DFS from every unvisited vertex so disconnected parts are checked too
    bool hasCycle() {
        bool* visited = new bool[n];
        for (int i = 0; i < n; i++)
            visited[i] = false;
        bool found = false;
        for (int i = 0; i < n && !found; i++)
            if (!visited[i])
                found = cycleFrom(i, -1, visited);
        delete[] visited;
        return found;
    }

    ~Graph() {
        for (int i = 0; i < n; i++) {
            AdjNode* a = head[i];
            while (a != nullptr) {
                AdjNode* t = a->next;
                delete a;
                a = t;
            }
        }
        delete[] head;
        delete[] tail;
    }
};

int readVertex(int n, string msg) {
    int x;
    cout << msg;
    while (!(cin >> x) || x < 0 || x >= n) {
        if (!cin)
            return -1;
        cout << "  vertex must be between 0 and " << n - 1 << ", try again: ";
    }
    return x;
}

int main() {
    int n, e;
    cout << "Enter number of vertices N: ";
    if (!(cin >> n) || n <= 0)
        return 1;
    cout << "Enter number of edges E: ";
    if (!(cin >> e) || e < 0)
        return 1;
    Graph g(n);
    cout << "Enter " << e << " edges as u v:" << endl;
    for (int i = 0; i < e; i++) {
        int u = readVertex(n, "");
        int v = readVertex(n, "");
        if (u < 0 || v < 0)
            return 1;
        g.addEdge(u, v);
    }
    cout << endl;
    g.print();
    cout << endl;
    int s = readVertex(n, "Enter starting vertex: ");
    if (s < 0)
        return 1;
    g.bfs(s);
    g.dfs(s);
    cout << endl;
    if (g.hasCycle())
        cout << "Cycle Detected in Graph" << endl;
    else
        cout << "No Cycle Found in Graph" << endl;
    return 0;
}
