#include <vector>

using namespace std;

class UnionFind {
  vector<int> parent;
  vector<int> rank;

public:
  explicit UnionFind(int n) : parent(n), rank(n, 0) {
    for (int i = 0; i < n; i++)
      parent[i] = i;
  }

  int find(int x) {
    if (parent[x] != x)
      parent[x] = find(parent[x]);
    return parent[x];
  }

  void unionSet(int x, int y) {
    int rx = find(x);
    int ry = find(y);
    if (rx == ry)
      return;
    if (rank[rx] < rank[ry])
      parent[rx] = ry;
    else if (rank[rx] > rank[ry])
      parent[ry] = rx;
    else {
      parent[ry] = rx;
      rank[rx]++;
    }
  }

  bool same(int x, int y) { return find(x) == find(y); }
};