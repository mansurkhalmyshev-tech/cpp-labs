#include <iostream>     // Ввод и вывод
#include <vector>       // Контейнер vector для таблиц ДП
#include <string>       // Строки для задачи LCS
#include <algorithm>    // max, min, reverse
#include <iomanip>      // setw для выравнивания таблиц
#include <clocale>      // setlocale для русской локали

using namespace std;

// ЧАСТЬ 1: ЗАДАЧА О РЮКЗАКЕ (Вариант 10: 2D таблица, не более K предметов)

struct KnapsackResult {                 // Структура результата решения задачи о рюкзаке
    int maxValue;                       // Максимальная суммарная стоимость
    vector<int> selectedItems;          // Индексы выбранных предметов
    vector<vector<int>> table;          // Двумерная таблица ДП (срез при k = K) для вывода
};

// dp[i][k][w] - максимальная стоимость среди первых i предметов,
// если берем не более k предметов с суммарным весом не более w
KnapsackResult knapsackAtMostK(int W, int K, const vector<int>& weights, const vector<int>& values) {
    int n = weights.size();             // Количество предметов
    vector<vector<vector<int>>> dp(n + 1, vector<vector<int>>(K + 1, vector<int>(W + 1, 0))); // Таблица, заполненная нулями

    for (int i = 1; i <= n; i++) {              // Перебираем предметы
        for (int k = 1; k <= K; k++) {          // Перебираем лимит количества предметов
            for (int w = 0; w <= W; w++) {      // Перебираем вместимость
                dp[i][k][w] = dp[i - 1][k][w];  // Вариант 1: предмет i-1 не берем
                if (weights[i - 1] <= w) {      // Если предмет помещается в рюкзак
                    dp[i][k][w] = max(dp[i][k][w],                                   // Вариант 2: берем предмет,
                        dp[i - 1][k - 1][w - weights[i - 1]] + values[i - 1]);       // лимит k уменьшается на 1, вес на weights[i-1]
                }
            }
        }
    }

    // Восстановление выбранных предметов
    vector<int> selected;               // Список выбранных предметов
    int k = K, w = W;                   // Начинаем с полного лимита и полной вместимости
    for (int i = n; i > 0; i--) {       // Идем от последнего предмета к первому
        if (dp[i][k][w] != dp[i - 1][k][w]) {   // Значение изменилось, значит предмет i-1 выбран
            selected.push_back(i - 1);  // Запоминаем индекс предмета
            w -= weights[i - 1];        // Уменьшаем оставшуюся вместимость
            k--;                        // Уменьшаем оставшийся лимит предметов
        }
    }
    reverse(selected.begin(), selected.end());  // Разворачиваем список, чтобы индексы шли по возрастанию

    vector<vector<int>> table(n + 1, vector<int>(W + 1)); // Двумерный срез таблицы для вывода
    for (int i = 0; i <= n; i++)
        for (int x = 0; x <= W; x++) table[i][x] = dp[i][K][x]; // Берем слой k = K

    return { dp[n][K][W], selected, table };    // Ответ лежит в dp[n][K][W]
}

// Вывод двумерной таблицы ДП для рюкзака
void printKnapsackTable(const vector<vector<int>>& t) {
    int W = t[0].size() - 1;            // Максимальная вместимость
    cout << "Таблица ДП (срез при k = K):" << endl;
    cout << "i\\w |";                   // Заголовок строки
    for (int w = 0; w <= W; w++) cout << setw(4) << w; // Номера столбцов (вес)
    cout << endl << "----+" << string(4 * (W + 1), '-') << endl; // Разделитель
    for (size_t i = 0; i < t.size(); i++) {             // Строки таблицы
        cout << setw(3) << i << " |";   // Номер строки (количество рассмотренных предметов)
        for (int w = 0; w <= W; w++) cout << setw(4) << t[i][w]; // Значения ячеек
        cout << endl;
    }
}

// ЧАСТЬ 2: LCS (Вариант 10: табличный метод, ограничение на длину)

struct LCSResult {                      // Структура результата LCS
    int fullLength;                     // Длина обычной LCS
    string fullLCS;                     // Сама LCS
    int limitedLength;                  // Длина с учетом ограничения L
    string limitedLCS;                  // Подпоследовательность длиной не более L
    vector<vector<int>> dp;             // Таблица ДП
};

LCSResult lcsLimited(const string& X, const string& Y, int L) {
    int m = X.length();                 // Длина первой строки
    int n = Y.length();                 // Длина второй строки
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0)); // Таблица (m+1) x (n+1), нулевая строка и столбец равны 0

    for (int i = 1; i <= m; i++) {              // Проходим по символам X
        for (int j = 1; j <= n; j++) {          // Проходим по символам Y
            if (X[i - 1] == Y[j - 1]) {         // Символы совпали
                dp[i][j] = dp[i - 1][j - 1] + 1;        // Увеличиваем длину на 1 по диагонали
            } else {                            // Символы не совпали
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]); // Берем лучшее из верхней и левой ячеек
            }
        }
    }

    // Восстановление LCS
    string lcs = "";                    // Результирующая подпоследовательность
    int i = m, j = n;                   // Начинаем с правого нижнего угла таблицы
    while (i > 0 && j > 0) {            // Пока не дошли до границы
        if (X[i - 1] == Y[j - 1]) {     // Символы совпали - он входит в LCS
            lcs += X[i - 1];            // Добавляем символ (в обратном порядке)
            i--; j--;                   // Двигаемся по диагонали
        } else if (dp[i - 1][j] > dp[i][j - 1]) {   // Сверху значение больше
            i--;                        // Идем вверх
        } else {                        // Слева значение не меньше
            j--;                        // Идем влево
        }
    }
    reverse(lcs.begin(), lcs.end());    // Разворачиваем строку в правильный порядок

    // Ограничение на длину: любой префикс общей подпоследовательности тоже является общей подпоследовательностью
    int lim = min((int)lcs.length(), max(L, 0)); // Итоговая длина = min(|LCS|, L)
    return { dp[m][n], lcs, lim, lcs.substr(0, lim), dp }; // Усекаем LCS до lim символов
}

// Вывод таблицы ДП для LCS
void printLCSTable(const string& X, const string& Y, const vector<vector<int>>& dp) {
    cout << "Таблица ДП:" << endl;
    cout << "      " << setw(3) << " ";  // Отступ под заголовок
    for (char c : Y) cout << setw(3) << c;  // Символы строки Y в заголовке
    cout << endl << "   ";
    for (size_t j = 0; j <= Y.size(); j++) cout << setw(3) << dp[0][j]; // Нулевая строка таблицы
    cout << endl;
    for (size_t i = 1; i <= X.size(); i++) {    // Остальные строки
        cout << setw(3) << X[i - 1];    // Символ строки X слева
        for (size_t j = 0; j <= Y.size(); j++) cout << setw(3) << dp[i][j]; // Значения ячеек
        cout << endl;
    }
}

// ЧАСТЬ 3: ДЕМОНСТРАЦИОННАЯ ПРОГРАММА

void runKnapsack() {                    // Режим 1: задача о рюкзаке
    int n, W, K;                        // Количество предметов, вместимость, лимит предметов
    cout << "Количество предметов: "; cin >> n;
    cout << "Вместимость рюкзака: "; cin >> W;
    cout << "Максимальное число предметов K: "; cin >> K;
    if (n < 0 || W < 0 || K < 0) {      // Проверка корректности данных
        cout << "Ошибка: параметры не могут быть отрицательными" << endl;
        return;
    }
    vector<int> weights(n), values(n);  // Веса и стоимости предметов
    for (int i = 0; i < n; i++) {       // Ввод предметов
        cout << "Предмет " << i << " (вес ценность): ";
        cin >> weights[i] >> values[i];
    }

    KnapsackResult r = knapsackAtMostK(W, K, weights, values); // Решаем задачу

    cout << endl << "Максимальная стоимость: " << r.maxValue << endl;
    cout << "Выбранные предметы (индексы): ";
    int totalW = 0, totalV = 0;         // Суммарный вес и стоимость выбранных предметов
    for (int idx : r.selectedItems) {
        cout << idx << " ";
        totalW += weights[idx];
        totalV += values[idx];
    }
    cout << endl << "Количество выбранных: " << r.selectedItems.size() << " (K = " << K << ")" << endl;
    cout << "Суммарный вес: " << totalW << " (из " << W << "), суммарная ценность: " << totalV << endl << endl;
    printKnapsackTable(r.table);        // Выводим таблицу ДП
}

void runLCS() {                         // Режим 2: LCS
    string X, Y; int L;                 // Две строки и ограничение на длину
    cout << "Строка X: "; cin >> X;
    cout << "Строка Y: "; cin >> Y;
    cout << "Ограничение на длину L: "; cin >> L;

    LCSResult r = lcsLimited(X, Y, L);  // Решаем задачу

    cout << endl << "Длина обычной LCS: " << r.fullLength << endl;
    cout << "LCS: " << r.fullLCS << endl;
    cout << "Ограничение L = " << L << endl;
    cout << "Длина результата с ограничением: " << r.limitedLength << endl;
    cout << "Подпоследовательность с ограничением: " << r.limitedLCS << endl << endl;
    printLCSTable(X, Y, r.dp);          // Выводим таблицу ДП
}

int main() {
    setlocale(LC_ALL, "ru");            // Русская локаль для вывода

    int mode;                           // Выбор задачи
    cout << "1 - Задача о рюкзаке (не более K предметов)" << endl;
    cout << "2 - LCS с ограничением на длину" << endl;
    cout << "Выберите задачу: "; cin >> mode;
    cout << endl;

    if (mode == 1) runKnapsack();       // Запускаем рюкзак
    else if (mode == 2) runLCS();       // Запускаем LCS
    else cout << "Неверный выбор" << endl;

    return 0;
}
