#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <random>
#include <chrono>
#include <string>
#include <unordered_map>
#include <climits>

using namespace std;
using namespace chrono;



// Структура ребра для списка смежности
struct AdjEdge {
    int to;
    int weight;
};

// Элемент очереди с приоритетами (хранит вес, текущую вершину и родителя)
struct PQNode {
    int weight;
    int u;
    int parent;

    // Перегрузка оператора для работы min-heap (наверху самый маленький вес)
    bool operator>(const PQNode& other) const {
        return weight > other.weight;
    }
};

class PrimMST {
private:
    int V;                              // Количество вершин
    vector<vector<AdjEdge>> adj;        // Список смежности

public:
    // Конструктор: инициализирует граф на V вершин
    PrimMST(int vertices) : V(vertices) {
        adj.resize(V);
    }

    // Добавление неориентированного взвешенного ребра
    void addEdge(int u, int v, int weight) {
        adj[u].push_back({ v, weight });
        adj[v].push_back({ u, weight });
    }

    // Поиск MST с выводом рёбер в порядке их добавления
    int findMST(int start = 0) {
        vector<int> minEdge(V, INT_MAX); // Минимальный вес ребра для входа в вершину
        vector<bool> inMST(V, false);    // Флаг: включена ли вершина в остов
        priority_queue<PQNode, vector<PQNode>, greater<PQNode>> pq;

        int totalWeight = 0;
        int addedVertices = 0;

        minEdge[start] = 0;
        pq.push({ 0, start, -1 });         // Стартовая вершина не имеет родителя (-1)

        cout << "Рёбра MST в порядке добавления:" << endl;

        while (!pq.empty()) {
            PQNode current = pq.top();
            pq.pop();

            int u = current.u;
            int w = current.weight;
            int p = current.parent;

            // Если вершина уже в остове, пропускаем устаревшую запись из очереди
            if (inMST[u]) continue;

            inMST[u] = true;             // Включаем вершину в MST
            totalWeight += w;            // Прибавляем вес ребра к общей сумме
            addedVertices++;

            // Выводим ребро сразу в момент добавления (кроме самой первой вершины)
            if (p != -1) {
                cout << "  " << addedVertices - 1 << ". " << p << " - " << u
                    << " (вес: " << w << ")" << endl;
            }

            // Просматриваем всех соседей текущей вершины
            for (const auto& edge : adj[u]) {
                int v = edge.to;
                int edgeWeight = edge.weight;

                // Если сосед ещё не в MST и найден более дешёвый путь до него
                if (!inMST[v] && edgeWeight < minEdge[v]) {
                    minEdge[v] = edgeWeight;
                    pq.push({ edgeWeight, v, u });
                }
            }
        }

        // Проверка: если добавлены не все вершины, граф не связный
        if (addedVertices != V) {
            cout << "Граф не связный!" << endl;
            return -1;
        }

        return totalWeight;
    }
};


class DSU {
private:
    vector<int> parent; // Массив родителей для каждого элемента
    vector<int> rank;   // Ранг (примерная глубина) дерева

public:
    // Конструктор: изначально каждый элемент находится в своём множестве
    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    // Поиск корня множества со сжатием пути
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); // Подвешиваем напрямую к корню
        }
        return parent[x];
    }

    // Объединение двух множеств по рангу (возвращает true, если объединение произошло)
    bool unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);

        if (rootX == rootY) return false; // Уже в одном множестве (будет цикл)

        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        }
        else if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        }
        else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
        return true;
    }
};

// Структура ребра для списка рёбер (алгоритм Краскала)
struct Edge {
    int u, v, weight;

    // Сортировка по возрастанию веса
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

class KruskalMST {
private:
    int V;
    vector<Edge> edges;

public:
    KruskalMST(int vertices) : V(vertices) {}

    void addEdge(int u, int v, int weight) {
        edges.push_back({ u, v, weight });
    }

    // Построение MST алгоритмом Краскала с DSU
    long long findMST(vector<Edge>& mstResult) {
        mstResult.clear();
        // 1. Сортируем все рёбра по весу
        sort(edges.begin(), edges.end());

        DSU dsu(V);
        long long totalWeight = 0;

        // 2. Проходим по отсортированным рёбрам
        for (const auto& e : edges) {
            // Если вершины в разных компонентах, объединяем их
            if (dsu.unite(e.u, e.v)) {
                totalWeight += e.weight;
                mstResult.push_back(e);
                if ((int)mstResult.size() == V - 1) break; // Остов построен
            }
        }

        return totalWeight;
    }
};



void solveRoadNetwork(const vector<string>& cities, vector<Edge>& roads) {
    int n = cities.size();
    sort(roads.begin(), roads.end());

    DSU dsu(n);
    int totalCost = 0;
    vector<Edge> builtRoads;

    for (const auto& r : roads) {
        if (dsu.unite(r.u, r.v)) {
            totalCost += r.weight;
            builtRoads.push_back(r);
        }
    }

    // Если удалось соединить все N городов (построено N-1 дорог)
    if ((int)builtRoads.size() == n - 1) {
        cout << "Минимальная стоимость: " << totalCost << endl;
        cout << "Дороги для строительства:" << endl;
        for (const auto& r : builtRoads) {
            cout << "  " << cities[r.u] << "-" << cities[r.v]
                << " (" << r.weight << ")" << endl;
        }
    }
    else {
        // Если граф не связный, группируем города по корням в DSU
        cout << "Граф не связный! Компоненты связности:" << endl;
        unordered_map<int, vector<string>> components;
        for (int i = 0; i < n; i++) {
            components[dsu.find(i)].push_back(cities[i]);
        }

        int compIndex = 1;
        for (const auto& pair : components) {
            cout << "  Компонента " << compIndex++ << ": ";
            for (size_t i = 0; i < pair.second.size(); i++) {
                cout << pair.second[i] << (i + 1 < pair.second.size() ? ", " : "");
            }
            cout << endl;
        }
    }
}

int main() {
    setlocale(LC_ALL, "ru"); // Включаем русский язык для консоли

    // --- ЧАСТЬ 1: Алгоритм Прима с priority_queue ---
    cout << "=== ЧАСТЬ 1: Алгоритм Прима (priority_queue) ===" << endl;
    PrimMST primGraph(5);
    primGraph.addEdge(0, 1, 2);
    primGraph.addEdge(0, 3, 6);
    primGraph.addEdge(1, 2, 3);
    primGraph.addEdge(1, 3, 8);
    primGraph.addEdge(1, 4, 5);
    primGraph.addEdge(2, 4, 7);
    primGraph.addEdge(3, 4, 9);

    int primWeight = primGraph.findMST(0);
    cout << "Общий вес MST: " << primWeight << endl << endl;

    // --- ЧАСТЬ 2: Алгоритм Краскала с DSU на графе V = 1000 ---
    cout << "=== ЧАСТЬ 2: Алгоритм Краскала с DSU (V = 1000) ===" << endl;
    const int V_LARGE = 1000;
    KruskalMST kruskalGraph(V_LARGE);
    mt19937 rng(42);
    uniform_int_distribution<int> weightDist(1, 100);
    uniform_int_distribution<int> vertDist(0, V_LARGE - 1);

    // Гарантируем связность графа
    for (int i = 1; i < V_LARGE; i++) {
        kruskalGraph.addEdge(i - 1, i, weightDist(rng));
    }
    // Добавляем 15000 случайных рёбер
    int totalEdges = V_LARGE - 1;
    for (int i = 0; i < 15000; i++) {
        int u = vertDist(rng);
        int v = vertDist(rng);
        if (u != v) {
            kruskalGraph.addEdge(u, v, weightDist(rng));
            totalEdges++;
        }
    }

    vector<Edge> largeMST;
    auto start = high_resolution_clock::now();
    long long kruskalWeight = kruskalGraph.findMST(largeMST);
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start).count();

    cout << "Вершин: " << V_LARGE << ", Рёбер: " << totalEdges << endl;
    cout << "Рёбер в построенном MST: " << largeMST.size() << endl;
    cout << "Общий вес MST: " << kruskalWeight << endl;
    cout << "Время работы алгоритма Краскала: " << duration << " мкс" << endl << endl;

    // --- ЧАСТЬ 3: Применение MST (Прокладка сетей) ---
    cout << "=== ЧАСТЬ 3: Задача о прокладке сетей ===" << endl;
    vector<string> cities = { "A", "B", "C", "D", "E", "F" };
    unordered_map<string, int> cityId;
    for (int i = 0; i < (int)cities.size(); i++) cityId[cities[i]] = i;

    vector<Edge> roads = {
        {cityId["A"], cityId["B"], 4},
        {cityId["A"], cityId["C"], 3},
        {cityId["B"], cityId["C"], 2},
        {cityId["B"], cityId["D"], 2},
        {cityId["C"], cityId["E"], 3},
        {cityId["D"], cityId["E"], 5},
        {cityId["E"], cityId["F"], 5}
    };

    solveRoadNetwork(cities, roads);

    // Проверка на несвязном графе
    cout << "\nТест на несвязном графе:" << endl;
    vector<string> discCities = { "A", "B", "C", "D" };
    vector<Edge> discRoads = {
        {0, 1, 5}, // A - B
        {2, 3, 8}  // C - D
    };
    solveRoadNetwork(discCities, discRoads);

    return 0;
}