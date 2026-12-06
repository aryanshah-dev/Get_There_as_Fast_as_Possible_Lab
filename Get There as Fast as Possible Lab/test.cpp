
#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>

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

vector<vector<pair<int, int>>> createSparseGraph(int n) {

    vector<vector<pair<int, int>>> graph(n);

    for (int i = 0; i < n - 1; i++) {
        graph[i].push_back({i + 1, 1});
    }

    for (int i = 0; i < n - 2; i++) {
        graph[i].push_back({i + 2, 3});
    }

    return graph;
}

vector<vector<pair<int, int>>> createDenseGraph(int n) {

    vector<vector<pair<int, int>>> graph(n);

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            graph[i].push_back({j, j - i});
        }
    }

    return graph;
}

vector<vector<pair<int, int>>> createDisconnectedGraph(int n) {

    vector<vector<pair<int, int>>> graph(n);

    int middle = n / 2;

    for (int i = 0; i < middle - 1; i++) {
        graph[i].push_back({i + 1, 1});
    }

    for (int i = middle; i < n - 1; i++) {
        graph[i].push_back({i + 1, 1});
    }

    return graph;
}

TEST_CASE("Dijkstra Correctness Tests") {

    vector<vector<pair<int, int>>> graph(6);

    graph[1].push_back({2, 1});
    graph[1].push_back({3, 1});
    graph[1].push_back({5, 1});
    graph[2].push_back({4, 1});
    graph[4].push_back({3, 1});
    graph[3].push_back({5, 1});

    REQUIRE(dijkstra(graph, 1, 2) == 1);
    REQUIRE(dijkstra(graph, 1, 5) == 1);
    REQUIRE(dijkstra(graph, 2, 5) == 3);
    REQUIRE(dijkstra(graph, 5, 1) == -1);
    REQUIRE(dijkstra(graph, 2, 1) == -1);
    REQUIRE(dijkstra(graph, 1, 1) == 0);
    REQUIRE(dijkstra(graph, 6, 1) == -1);
}

TEST_CASE("Disconnected Graph Correctness Test") {

    auto graph = createDisconnectedGraph(10);

    REQUIRE(dijkstra(graph, 0, 4) == 4);
    REQUIRE(dijkstra(graph, 5, 9) == 4);
    REQUIRE(dijkstra(graph, 0, 9) == -1);
}

TEST_CASE("Dense Graph Correctness Test") {

    auto graph = createDenseGraph(10);

    REQUIRE(dijkstra(graph, 0, 9) == 9);
    REQUIRE(dijkstra(graph, 2, 7) == 5);
}

TEST_CASE("Sparse Graph Benchmarks") {

    auto graph100 = createSparseGraph(100);
    auto graph500 = createSparseGraph(500);
    auto graph1000 = createSparseGraph(1000);
    auto graph2000 = createSparseGraph(2000);
    auto graph5000 = createSparseGraph(5000);

    BENCHMARK("Sparse - 100 Nodes") {
        return dijkstra(graph100, 0, 99);
    };

    BENCHMARK("Sparse - 500 Nodes") {
        return dijkstra(graph500, 0, 499);
    };

    BENCHMARK("Sparse - 1000 Nodes") {
        return dijkstra(graph1000, 0, 999);
    };

    BENCHMARK("Sparse - 2000 Nodes") {
        return dijkstra(graph2000, 0, 1999);
    };

    BENCHMARK("Sparse - 5000 Nodes") {
        return dijkstra(graph5000, 0, 4999);
    };
}

TEST_CASE("Dense Graph Benchmarks") {

    auto graph100 = createDenseGraph(100);
    auto graph250 = createDenseGraph(250);
    auto graph500 = createDenseGraph(500);
    auto graph1000 = createDenseGraph(1000);

    BENCHMARK("Dense - 100 Nodes") {
        return dijkstra(graph100, 0, 99);
    };

    BENCHMARK("Dense - 250 Nodes") {
        return dijkstra(graph250, 0, 249);
    };

    BENCHMARK("Dense - 500 Nodes") {
        return dijkstra(graph500, 0, 499);
    };

    BENCHMARK("Dense - 1000 Nodes") {
        return dijkstra(graph1000, 0, 999);
    };
}

TEST_CASE("Disconnected Graph Benchmarks") {

    auto graph100 = createDisconnectedGraph(100);
    auto graph500 = createDisconnectedGraph(500);
    auto graph1000 = createDisconnectedGraph(1000);
    auto graph2000 = createDisconnectedGraph(2000);
    auto graph5000 = createDisconnectedGraph(5000);

    BENCHMARK("Disconnected - 100 Nodes") {
        return dijkstra(graph100, 0, 99);
    };

    BENCHMARK("Disconnected - 500 Nodes") {
        return dijkstra(graph500, 0, 499);
    };

    BENCHMARK("Disconnected - 1000 Nodes") {
        return dijkstra(graph1000, 0, 999);
    };

    BENCHMARK("Disconnected - 2000 Nodes") {
        return dijkstra(graph2000, 0, 1999);
    };

    BENCHMARK("Disconnected - 5000 Nodes") {
        return dijkstra(graph5000, 0, 4999);
    };
}
