#include <iostream> 
#include <vector>   
#include <stack>     
#include <queue>     
#include <algorithm> 
#include <windows.h> 

using namespace std;


class Graph {
private:
    int V;                      // Количество вершин в графе
    vector<vector<int>> matrix; // Двумерный массив (матрица) для хранения связей

public:
    // Конструктор: создает матрицу размера V x V и заполняет её нулями
    Graph(int vertices) : V(vertices) {
        matrix.resize(V, vector<int>(V, 0));
    }

    // Метод добавления ребра между вершинами u и v
    void addEdge(int u, int v) {
        matrix[u][v] = 1; // Связь от u к v
        matrix[v][u] = 1; // Связь от v к u (так как граф неориентированный)
    }

    // Метод для красивого вывода матрицы смежности в консоль
    void printMatrix() {
        cout << "=== Матрица смежности ===" << endl;

        // Выводим верхнюю строку с номерами столбцов
        cout << "  ";
        for (int i = 0; i < V; i++) cout << i << " ";
        cout << "\n";

        // Выводим саму матрицу
        for (int i = 0; i < V; i++) {
            cout << i << " "; // Номер строки
            for (int j = 0; j < V; j++) {
                cout << matrix[i][j] << " "; // Значение (0 или 1)
            }
            cout << endl;
        }
        cout << endl;
    }

    // Итеративный поиск в глубину (DFS)
    void DFS_iterative(int start) {
        vector<bool> visited(V, false); // Массив посещенных вершин (изначально все false)
        stack<int> st;                  // Стек для хранения вершин

        st.push(start);       // Кладем стартовую вершину в стек
        visited[start] = true; // Отмечаем её как посещенную

        cout << "Итеративный DFS (от " << start << "): ";

        while (!st.empty()) {
            int v = st.top(); // Берем верхнюю вершину из стека
            st.pop();         // Удаляем её из стека

            cout << v << " "; // Выводим её (обработка)

            // Перебираем соседей в обратном порядке (от V-1 до 0)
            // Это нужно, чтобы при извлечении из стека они шли по возрастанию
            for (int u = V - 1; u >= 0; u--) {
                if (matrix[v][u] == 1 && !visited[u]) { // Если есть ребро и сосед не посещен
                    visited[u] = true; // Сразу отмечаем как посещенного (защита от дублей)
                    st.push(u);        // Кладем в стек
                }
            }
        }
        cout << endl;
    }

    // Поиск в ширину (BFS)
    void BFS(int start) {
        vector<bool> visited(V, false); // Массив посещенных вершин
        queue<int> q;                   // Очередь для хранения вершин

        visited[start] = true; // Отмечаем стартовую вершину
        q.push(start);         // Добавляем её в очередь

        cout << "BFS (от " << start << "): ";

        while (!q.empty()) {
            int v = q.front(); // Берем первого из очереди
            q.pop();           // Удаляем из очереди
            cout << v << " ";  // Выводим

            // Перебираем всех соседей по порядку (от 0 до V-1)
            for (int u = 0; u < V; u++) {
                if (matrix[v][u] == 1 && !visited[u]) { // Если есть связь и сосед не посещен
                    visited[u] = true; // Отмечаем
                    q.push(u);         // Добавляем в конец очереди
                }
            }
        }
        cout << endl;
    }

    // Поиск и вывод компонент связности
    int countConnectedComponents() {
        vector<bool> visited(V, false); // Массив посещенных вершин для всего графа
        int components = 0;             // Счетчик компонент

        cout << "\n=== Компоненты связности ===" << endl;

        // Проходим по всем вершинам от 0 до V-1
        for (int i = 0; i < V; i++) {
            // Если вершина еще не посещена, значит это новая компонента связности
            if (!visited[i]) {
                components++;
                cout << "Компонента " << components << ": ";

                // Запускаем обход (BFS) из этой вершины, чтобы собрать всю компоненту
                queue<int> q;
                visited[i] = true;
                q.push(i);

                while (!q.empty()) {
                    int v = q.front();
                    q.pop();
                    cout << v << " "; // Выводим вершину текущей компоненты

                    for (int u = 0; u < V; u++) {
                        if (matrix[v][u] == 1 && !visited[u]) {
                            visited[u] = true;
                            q.push(u);
                        }
                    }
                }
                cout << endl;
            }
        }
        return components; // Возвращаем общее количество найденных компонент
    }

    // Поиск кратчайшего пути с помощью BFS
    void shortestPath(int start, int end) {
        vector<int> dist(V, -1); // Массив расстояний (изначально -1, т.е. "неизвестно")
        vector<int> prev(V, -1); // Массив предков (для восстановления пути)
        queue<int> q;

        dist[start] = 0; // Расстояние до стартовой вершины = 0
        q.push(start);   // Добавляем старт в очередь

        while (!q.empty()) {
            int v = q.front();
            q.pop();

            if (v == end) break; // Если дошли до цели, дальше искать не нужно

            for (int u = 0; u < V; u++) {
                // Если есть ребро и вершина u еще не была посещена (dist == -1)
                if (matrix[v][u] == 1 && dist[u] == -1) {
                    dist[u] = dist[v] + 1; // Расстояние до соседа на 1 больше
                    prev[u] = v;           // Запоминаем, что пришли из вершины v
                    q.push(u);
                }
            }
        }

        cout << "Кратчайший путь от " << start << " до " << end << ": ";

        // Если dist[end] осталось -1, значит пути не существует
        if (dist[end] == -1) {
            cout << "не существует" << endl;
            return;
        }

        // Восстановление пути (идем с конца в начало по массиву prev)
        vector<int> path;
        for (int v = end; v != -1; v = prev[v]) {
            path.push_back(v);
        }
        reverse(path.begin(), path.end()); // Разворачиваем путь, чтобы он шел от start к end

        // Выводим путь
        for (int i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << " (длина: " << dist[end] << ")" << endl;
    }
};

int main() {
    // Включаем поддержку русского языка в консоли Windows
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    // Создаем граф на 6 вершин (от 0 до 5)
    Graph g(6);

    // Добавляем рёбра (связи). Граф плотный, почти все вершины связаны друг с другом.
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(0, 3);
    g.addEdge(1, 2);
    g.addEdge(1, 4);
    g.addEdge(2, 3);
    g.addEdge(2, 4);
    g.addEdge(2, 5);
    g.addEdge(3, 5);
    g.addEdge(4, 5);

    // 1. Выводим матрицу смежности на экран
    g.printMatrix();

    // 2. Выполняем обходы (задание варианта 10)
    cout << "=== Обходы графа ===" << endl;
    g.DFS_iterative(0); // Итеративный DFS
    g.BFS(0);           // BFS

    // 3. Находим и выводим компоненты связности (Часть 3)
    int comps = g.countConnectedComponents();
    cout << "Всего компонент связности: " << comps << endl;

    // 4. Ищем кратчайшие пути (Часть 3)
    cout << "\n=== Поиск кратчайшего пути ===" << endl;
    g.shortestPath(0, 5); // Ищем путь из 0 в 5
    g.shortestPath(1, 3); // Ищем путь из 1 в 3

    return 0; // Завершаем программу
}