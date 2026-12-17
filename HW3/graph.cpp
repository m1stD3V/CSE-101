// CSE 101 Programming Assignment: Six Degrees of Kevin Bacon
// Name: Ernest Jennison
// CruzID: 2140574
//
// Implement every function declared in graph.h. You may add your own helper
// functions, but mark them static. Do not use std::queue, std::deque, or
// std::priority_queue: use your own Queue from queue.h.
#include <string>
#include <vector>
#include "graph.h"
#include "queue.h"

// ---------------------------------------------------------------------------
// Part 2: building the graph (Section 4)
// ---------------------------------------------------------------------------

int addActor(Graph& g, const std::string& name) {
    int existing = findActor(g, name);
    if (existing != -1) return existing;

    int id = g.actorName.size();
    g.actorName.push_back(name);
    g.actorId[name] = id;
    g.adj.push_back({});
    return id;
}

int findActor(const Graph& g, const std::string& name) {
    auto it = g.actorId.find(name);
    return it == g.actorId.end() ? -1 : it->second;
}

void addMovie(Graph& g, const std::string& title, const std::vector<int>& cast) {
    int movie = g.movieTitle.size();
    g.movieTitle.push_back(title);

    for (size_t i = 0; i < cast.size(); i++) {
      for (size_t j = i + 1; j< cast.size(); j++) {
        int a = cast[i], b = cast[j];
        if (a == b) continue;
        g.adj[a].push_back({b, movie});
        g.adj[b].push_back({a, movie});
      }
    }
}

static std::vector<int> neighbors(const Graph& g, int actor) {
  std::vector<bool> seen(g.adj.size(), false);
  std::vector<int> result;
  for (const Edge& e : g.adj[actor]) {
    if (!seen[e.actor]) {
      seen[e.actor] = true;
      result.push_back(e.actor);
    }
  }
  return result;
}

int costars(const Graph& g, int actor) {
    return neighbors(g, actor).size();
}

int common(const Graph& g, int a, int b) {
    std::vector<bool> isNeighborOfB(g.adj.size(), false);
    for (const Edge& e : g.adj[b]) isNeighborOfB[e.actor] = true;

    int count = 0;
    for (int v : neighbors(g, a)) {
      if (v != a && v != b && isNeighborOfB[v]) count++;
    }
    return count;
}

// ---------------------------------------------------------------------------
// Part 3: shortest paths (Section 5)
// ---------------------------------------------------------------------------

void bfs(const Graph& g, int source, int blocked, int maxDist,
         std::vector<int>& dist, std::vector<Edge>& parent) {
    dist.assign(g.adj.size(), -1);
    parent.assign(g.adj.size(), {-1, -1});

    Queue q;
    dist[source] = 0;
    enqueue(q, source);

    while (!isEmpty(q)) {
      int u = dequeue(q);
      if (dist[u] == maxDist) continue;

      for (const Edge& e : g.adj[u]) {
        int v = e.actor;
        if (v == blocked || dist[v] != -1) continue;
        dist[v] = dist[u] + 1;
        parent[v] = {u, e.movie};
        enqueue(q, v);
      }
    }
}

std::string formatPath(const Graph& g, int source, int target,
                       const std::vector<Edge>& parent) {
    if (source == target) return g.actorName[source];

    Edge p = parent[target];
    return formatPath(g, source, p.actor, parent) + " -(" + g.movieTitle[p.movie] + ")- " + g.actorName[target]; 
}

// ---------------------------------------------------------------------------
// Part 4: one BFS, different questions (Section 6)
// ---------------------------------------------------------------------------

int within(const Graph& g, int actor, int k) {
    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, actor, -1, k, dist, parent);

    int count = 0;
    for (int d : dist) {
      if (d >= 1) count++;
    }
    return count;
}

int farthest(const Graph& g, int actor) {
    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, actor, -1, -1, dist, parent);
    int best = 0;
    for (int d: dist) {
      if (d > best) best = d;
    }
    return best;
}

int avoid(const Graph& g, int a, int b, int blocked) {
    if (blocked == a || blocked == b) return -1;

    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, a, blocked, -1, dist, parent);
    return dist[b];
}

// ---------------------------------------------------------------------------
// Part 5: new BFS techniques (Section 7)
// ---------------------------------------------------------------------------

int countShortestPaths(const Graph& g, int a, int b) {
    const int MOD = 1000000007;

    std::vector<int> dist(g.adj.size(), -1);
    std::vector<long long> ways(g.adj.size(), 0);
    std::vector<int> lastFrom(g.adj.size(), -1);
    Queue q;
    dist[a] = 0;
    ways[a] = 1;
    enqueue(q, a);

    while(!isEmpty(q)) {
      int u = dequeue(q);
      for (const Edge& e : g.adj[u]) {
        int v = e.actor;
        if (dist[v] == -1) {
          dist[v] = dist[u] + 1;
          enqueue(q, v);
        }
        if (dist[v] == dist[u] + 1 && lastFrom[v] != u) {
          ways[v] = (ways[v] + ways[u]) % MOD;
          lastFrom[v] = u;
        }
      }
    }
    return dist[b] == -1 ? 0 : ways[b];
}

int meet(const Graph& g, int a, int b) {
    std::vector<int> fromA, fromB;
    std::vector<Edge> parent;
    bfs(g, a, -1, -1, fromA, parent);
    bfs(g, b, -1, -1, fromB, parent);

    if (fromA[b] == -1) return 0;

    int count = 0;
    for (size_t v = 0; v < fromA.size(); v++) {
      if (fromA[v] != -1 && fromA[v] + fromB[v] == fromA[b]) count++;
    }
    return count;
}
