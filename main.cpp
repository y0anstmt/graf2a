#include <algorithm>
#include <climits>
#include <iostream>
#include <fstream>
#include <queue>
#include <vector>
using namespace std;

void bfs(vector<vector<int>>& graph, vector<int>& distance, vector<int>& parent, int start) {
    queue<int> q;
    q.push(start);
    distance[start] = 0;
    parent[start] = -1;
    while (!q.empty()) {
        int nod = q.front();
        q.pop();
        for (int vec : graph[nod]) {
            if (distance[vec] == INT_MAX) {
                distance[vec] = distance[nod] + 1;
                parent[vec] = nod;
                q.push(vec);
            }
        }
    }
}

void reconstruire(vector<int>& parent, vector<int>& distance, int target) {
    if (distance[target] == INT_MAX) {
        cout << "nu exista drum spre " << target << endl;
        return;
    }
    vector<int> drum;
    for (int v = target; v != -1; v = parent[v])
        drum.push_back(v);
    reverse(drum.begin(), drum.end());
    cout << "Drum minim: ";
    for (int v : drum)
        cout << v << " ";
    cout << endl;
}

int main() {
    ifstream in("C:\\Users\\StamatinIoan\\CLionProjects\\Graf\\lab2a\\in.txt");
    if (!in) {
        cerr << "Nu s-a putut deschide fisierul!" << endl;
        return 1;
    }

    int n, m;
    in >> n >> m;

    vector<vector<int>> graph(n + 1);
    vector<int> distance(n + 1, INT_MAX);
    vector<int> parent(n + 1, -1);

    for (int i = 0; i < m; i++) {
        int x, y;
        in >> x >> y;
        graph[x].push_back(y);
        graph[y].push_back(x);
    }

    const int start = 1, target = 5;
    bfs(graph, distance, parent, start);
    reconstruire(parent, distance, target);
    return 0;
}