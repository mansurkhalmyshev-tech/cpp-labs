#include <iostream>     // Ввод и вывод
#include <vector>       // Контейнер vector
#include <string>       // Строки
#include <map>          // Контейнер map для подсчета частот слов
#include <sstream>      // istringstream для разбиения текста на слова
#include <fstream>      // Чтение текста из файла
#include <algorithm>    // sort, transform
#include <cctype>       // tolower, ispunct
#include <clocale>      // setlocale для русской локали

using namespace std;

// ЧАСТЬ 1: АЛГОРИТМ КНУТА-МОРРИСА-ПРАТТА (Вариант 10: поиск всех образцов из списка)

// Префикс-функция: pi[i] - длина наибольшего собственного префикса s[0..i], совпадающего с его суффиксом
vector<int> computePrefixFunction(const string& pattern) {
    int m = pattern.length();           // Длина образца
    vector<int> pi(m, 0);               // pi[0] всегда равно 0

    for (int i = 1; i < m; i++) {       // Вычисляем значения для остальных позиций
        int j = pi[i - 1];              // Начинаем с длины префикса для предыдущей позиции
        while (j > 0 && pattern[i] != pattern[j]) { // Пока символы не совпадают
            j = pi[j - 1];              // Переходим к следующему кандидату (меньшему префиксу-суффиксу)
        }
        if (pattern[i] == pattern[j]) { // Если символы совпали
            j++;                        // Удлиняем префикс на 1
        }
        pi[i] = j;                      // Сохраняем результат
    }
    return pi;
}

// Поиск всех вхождений образца в текст (включая перекрывающиеся)
vector<int> kmpSearch(const string& text, const string& pattern) {
    vector<int> positions;              // Позиции найденных вхождений (с нуля)
    int n = text.length();              // Длина текста
    int m = pattern.length();           // Длина образца

    if (m == 0 || m > n) return positions; // Пустой или слишком длинный образец - вхождений нет

    vector<int> pi = computePrefixFunction(pattern); // Префикс-функция образца

    int j = 0;                          // Количество совпавших символов образца
    for (int i = 0; i < n; i++) {       // Один проход по тексту, назад по тексту не возвращаемся
        while (j > 0 && text[i] != pattern[j]) {
            j = pi[j - 1];              // При несовпадении сдвигаем образец по префикс-функции
        }
        if (text[i] == pattern[j]) {    // Символы совпали
            j++;                        // Увеличиваем длину совпадения
        }
        if (j == m) {                   // Образец найден полностью
            positions.push_back(i - m + 1); // Запоминаем позицию начала вхождения
            j = pi[j - 1];              // Продолжаем поиск (допускаем перекрытие вхождений)
        }
    }
    return positions;
}

// Поиск всех образцов из списка: для каждого образца запускаем КМП
vector<pair<string, vector<int>>> searchAllPatterns(const string& text, const vector<string>& patterns) {
    vector<pair<string, vector<int>>> result;   // Пары (образец, список позиций)
    for (const string& p : patterns) {          // Перебираем образцы по порядку
        result.push_back({ p, kmpSearch(text, p) }); // Каждый образец ищем независимо
    }
    return result;
}

// ЧАСТЬ 2: STL (Вариант 10: топ K самых частых слов, map + vector + sort)

// Приведение слова к нормальному виду: нижний регистр (ASCII) и удаление знаков препинания по краям
string normalizeWord(string w) {
    transform(w.begin(), w.end(), w.begin(),
              [](unsigned char c) { return (char)tolower(c); }); // Переводим в нижний регистр
    while (!w.empty() && ispunct((unsigned char)w.front())) w.erase(w.begin()); // Убираем знаки в начале
    while (!w.empty() && ispunct((unsigned char)w.back())) w.pop_back();         // Убираем знаки в конце
    return w;
}

vector<pair<string, int>> topKWords(const string& text, int K) {
    map<string, int> freq;              // Словарь: слово -> количество вхождений
    istringstream iss(text);            // Поток для разбиения текста по пробелам
    string word;
    while (iss >> word) {               // Читаем слова одно за другим
        word = normalizeWord(word);     // Нормализуем слово
        if (!word.empty()) freq[word]++; // Пустые строки (одни знаки препинания) пропускаем
    }

    vector<pair<string, int>> items(freq.begin(), freq.end()); // Копируем пары из map в vector

    sort(items.begin(), items.end(),    // Сортируем: сначала по убыванию частоты,
         [](const pair<string, int>& a, const pair<string, int>& b) {
             if (a.second != b.second) return a.second > b.second;
             return a.first < b.first;  // при равной частоте - по алфавиту
         });

    if (K >= 0 && (int)items.size() > K) items.resize(K); // Оставляем только первые K элементов
    return items;
}

// ЧАСТЬ 3: ДЕМОНСТРАЦИОННАЯ ПРОГРАММА

// Чтение всего содержимого файла в строку
bool readFile(const string& name, string& text) {
    ifstream in(name);                  // Открываем файл
    if (!in) return false;              // Файл не открылся
    ostringstream buf;
    buf << in.rdbuf();                  // Читаем файл целиком
    text = buf.str();
    return true;
}

int main() {
    setlocale(LC_ALL, "ru");            // Русская локаль для вывода

    string text;
    int source;                         // Источник текста
    cout << "Источник текста (1 - клавиатура, 2 - файл): ";
    cin >> source;
    cin.ignore();                       // Убираем символ конца строки после числа
    if (source == 2) {
        string name;
        cout << "Имя файла: ";
        getline(cin, name);
        if (!readFile(name, text)) {    // Проверка, что файл удалось прочитать
            cout << "Ошибка: не удалось открыть файл" << endl;
            return 1;
        }
    } else {
        cout << "Введите текст: ";
        getline(cin, text);
    }

    int count;                          // Количество образцов
    cout << "Количество образцов: ";
    cin >> count;
    cin.ignore();
    vector<string> patterns(count);
    for (int i = 0; i < count; i++) {   // Ввод списка образцов
        cout << "Образец " << i + 1 << ": ";
        getline(cin, patterns[i]);
    }

    int K;                              // Сколько слов выводить в топе
    cout << "K для топ-K слов: ";
    cin >> K;

    // --- Часть 1: КМП ---
    cout << endl << "=== КМП: поиск образцов из списка ===" << endl;
    cout << "Текст: " << text << endl;
    auto results = searchAllPatterns(text, patterns);
    for (const auto& r : results) {     // Результаты по каждому образцу
        cout << endl << "Образец \"" << r.first << "\"" << endl;
        vector<int> pi = computePrefixFunction(r.first);
        cout << "Префикс-функция: ";
        for (int x : pi) cout << x << " ";
        cout << endl << "Найдено вхождений: " << r.second.size() << endl;
        if (!r.second.empty()) {
            cout << "Позиции: ";
            for (int pos : r.second) cout << pos << " ";
            cout << endl;
            if (text.find('\n') == string::npos) { // Визуализация только для однострочного текста
                cout << "Визуализация:" << endl << text << endl;
                for (int pos : r.second) {  // Под текстом выводим образец со сдвигом
                    cout << string(pos, ' ') << r.first << endl;
                }
            }
        }
    }

    // --- Часть 2: STL ---
    cout << endl << "=== STL: топ-" << K << " самых частых слов ===" << endl;
    auto top = topKWords(text, K);
    int place = 1;
    for (const auto& item : top) {      // Вывод результата
        cout << place++ << ". " << item.first << " - " << item.second << endl;
    }
    return 0;
}
