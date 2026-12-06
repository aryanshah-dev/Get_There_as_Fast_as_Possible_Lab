
#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <functional>

using namespace std;

int dijkstra(vector<vector<pair<int, int>>>& graph,
             int start, int end) {

    int n = graph.size();

    if (start < 0 || end < 0 || start >= n || end >= n)
        return -1;

    vector<int> distance(n, INT_MAX);

    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;

    distance[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {

        int currentDistance = pq.top().first;
        int currentNode = pq.top().second;

        pq.pop();

        if (currentDistance > distance[currentNode])
            continue;

        if (currentNode == end)
            return currentDistance;

        for (auto edge : graph[currentNode]) {

            int neighbor = edge.first;
            int weight = edge.second;

            int newDistance = currentDistance + weight;

            if (newDistance < distance[neighbor]) {

                distance[neighbor] = newDistance;
                pq.push({newDistance, neighbor});
            }
        }
    }

    return -1;
}

int main() {

    vector<vector<pair<int, int>>> graph(6);

    graph[1].push_back({2, 1});
    graph[1].push_back({3, 1});
    graph[1].push_back({5, 1});
    graph[2].push_back({4, 1});
    graph[4].push_back({3, 1});
    graph[3].push_back({5, 1});

    cout << dijkstra(graph, 1, 2) << endl;
    cout << dijkstra(graph, 1, 5) << endl;
    cout << dijkstra(graph, 2, 5) << endl;
    cout << dijkstra(graph, 5, 1) << endl;
    cout << dijkstra(graph, 2, 1) << endl;

    return 0;
}
