// Лабораторная работа №16. Проектирование иерархии классов.
// Средний уровень, вариант 10: «Еда» (расчёт калорийности, метод cook()).
// Автор: Халмышев Мансур Асланбекович, группа ПИЖ-б-о-25-1

#include <iostream>
#include <iomanip>
#include <memory>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;

// ================= Базовый абстрактный класс =================
class Food {
protected:
    string name;          // название блюда/продукта
    double weight;        // масса, г
    double kcalPer100;    // калорийность, ккал на 100 г
    double extraKcal;     // калории, добавленные при готовке (масло, сахар)
    bool   cooked;        // приготовлен ли продукт

    inline static int totalCount = 0;   // статический счётчик всех объектов Food

public:
    Food(const string& n, double w, double k)
        : name(n), weight(w), kcalPer100(k), extraKcal(0), cooked(false) {
        if (w <= 0 || k < 0)
            throw invalid_argument("Масса должна быть > 0, калорийность >= 0");
        ++totalCount;
    }

    // Копирующий конструктор тоже увеличивает счётчик
    Food(const Food& o)
        : name(o.name), weight(o.weight), kcalPer100(o.kcalPer100),
          extraKcal(o.extraKcal), cooked(o.cooked) {
        ++totalCount;
    }

    virtual ~Food() { --totalCount; }   // виртуальный деструктор

    // --- Чисто виртуальные методы ---
    virtual string getType() const = 0;
    virtual void cook() = 0;                         // приготовление
    virtual unique_ptr<Food> clone() const = 0;      // виртуальное клонирование

    // --- Виртуальные методы с реализацией по умолчанию ---
    virtual double calories() const {                // общая калорийность порции
        return weight * kcalPer100 / 100.0 + extraKcal;
    }
    virtual string details() const { return ""; }    // доп. информация потомка

    // --- Обычный метод ---
    void printInfo() const {
        cout << "[" << getType() << "] " << name
             << " | масса: " << fixed << setprecision(1) << weight << " г"
             << " | " << kcalPer100 << " ккал/100г"
             << " | всего: " << calories() << " ккал"
             << " | " << (cooked ? "приготовлено" : "сырое") << endl;
        string d = details();
        if (!d.empty()) cout << "    " << d << endl;
    }

    static int getTotalCount() { return totalCount; }
};

// ================= Производные классы =================
class Fruit : public Food {
    inline static int count = 0;
public:
    Fruit(const string& n, double w, double k) : Food(n, w, k) { ++count; }
    Fruit(const Fruit& o) : Food(o) { ++count; }
    ~Fruit() override { --count; }

    string getType() const override { return "Фрукт"; }

    // Запекание с сахаром: 10% сахара от массы (4 ккал/г), потеря 15% воды
    void cook() override {
        if (cooked) { cout << "  " << name << " уже запечён" << endl; return; }
        extraKcal += weight * 0.10 * 4.0;
        weight *= 0.85;
        cooked = true;
        cout << "  " << name << " запечён с сахаром" << endl;
    }

    unique_ptr<Food> clone() const override { return make_unique<Fruit>(*this); }
    string details() const override { return "Богат витаминами и клетчаткой"; }
    static int getCount() { return count; }
};

class Meat : public Food {
    inline static int count = 0;
public:
    Meat(const string& n, double w, double k) : Food(n, w, k) { ++count; }
    Meat(const Meat& o) : Food(o) { ++count; }
    ~Meat() override { --count; }

    string getType() const override { return "Мясо"; }

    // Жарка: +10 г масла (90 ккал), усушка 25%
    void cook() override {
        if (cooked) { cout << "  " << name << " уже зажарено" << endl; return; }
        extraKcal += 90.0;
        weight *= 0.75;
        cooked = true;
        cout << "  " << name << " обжарено на масле" << endl;
    }

    unique_ptr<Food> clone() const override { return make_unique<Meat>(*this); }
    string details() const override { return "Источник белка (калорийность включает масло при жарке)"; }
    static int getCount() { return count; }
};

class Pasta : public Food {
    inline static int count = 0;
public:
    Pasta(const string& n, double w, double k) : Food(n, w, k) { ++count; }
    Pasta(const Pasta& o) : Food(o) { ++count; }
    ~Pasta() override { --count; }

    string getType() const override { return "Макароны"; }

    // Варка: масса растёт в 2.2 раза, калорийность на 100 г падает
    void cook() override {
        if (cooked) { cout << "  " << name << " уже сварены" << endl; return; }
        weight *= 2.2;
        kcalPer100 /= 2.2;
        cooked = true;
        cout << "  " << name << " отварены (впитали воду)" << endl;
    }

    unique_ptr<Food> clone() const override { return make_unique<Pasta>(*this); }
    string details() const override { return "Углеводы: общая калорийность при варке не меняется"; }
    static int getCount() { return count; }
};

// ================= Фабрика объектов =================
enum class FoodType { Fruit, Meat, Pasta };

class FoodFactory {
public:
    static unique_ptr<Food> create(FoodType t, const string& n, double w, double k) {
        switch (t) {
            case FoodType::Fruit: return make_unique<Fruit>(n, w, k);
            case FoodType::Meat:  return make_unique<Meat>(n, w, k);
            case FoodType::Pasta: return make_unique<Pasta>(n, w, k);
        }
        throw invalid_argument("Неизвестный тип еды");
    }

    // Создание по строковому названию типа
    static unique_ptr<Food> create(const string& type, const string& n, double w, double k) {
        if (type == "fruit") return create(FoodType::Fruit, n, w, k);
        if (type == "meat")  return create(FoodType::Meat,  n, w, k);
        if (type == "pasta") return create(FoodType::Pasta, n, w, k);
        throw invalid_argument("Неизвестный тип еды: " + type);
    }
};

// ================= Вспомогательные функции =================
void printCounters() {
    cout << "  Счётчики: всего=" << Food::getTotalCount()
         << ", фрукты=" << Fruit::getCount()
         << ", мясо=" << Meat::getCount()
         << ", макароны=" << Pasta::getCount() << endl;
}

double totalCalories(const vector<unique_ptr<Food>>& meal) {
    double s = 0;
    for (const auto& f : meal) s += f->calories();   // полиморфный вызов
    return s;
}

// ================= main =================
int main() {
    cout << "=== 1. Создание объектов через фабрику ===" << endl;
    vector<unique_ptr<Food>> meal;
    meal.push_back(FoodFactory::create(FoodType::Fruit, "Яблоко", 200, 52));
    meal.push_back(FoodFactory::create("meat", "Говядина", 300, 250));
    meal.push_back(FoodFactory::create("pasta", "Спагетти", 100, 350));
    printCounters();

    cout << "\n=== 2. Информация до приготовления ===" << endl;
    for (const auto& f : meal) f->printInfo();
    cout << "Итого: " << fixed << setprecision(1) << totalCalories(meal) << " ккал" << endl;

    cout << "\n=== 3. Приготовление (полиморфный cook()) ===" << endl;
    for (auto& f : meal) f->cook();

    cout << "\n=== 4. Информация после приготовления ===" << endl;
    for (const auto& f : meal) f->printInfo();
    cout << "Итого: " << totalCalories(meal) << " ккал" << endl;

    cout << "\n=== 5. Клонирование (виртуальный clone()) ===" << endl;
    auto copy = meal[1]->clone();
    copy->printInfo();
    copy->cook();   // клон уже приготовлен
    printCounters();

    cout << "\n=== 6. Время жизни объектов и счётчики ===" << endl;
    {
        auto temp = FoodFactory::create("fruit", "Груша", 150, 57);
        cout << "  Внутри блока:" << endl;
        printCounters();
    }
    cout << "  После выхода из блока:" << endl;
    printCounters();

    cout << "\n=== 7. Обработка ошибок фабрики ===" << endl;
    try {
        auto bad = FoodFactory::create("pizza", "Маргарита", 400, 270);
    } catch (const invalid_argument& e) {
        cout << "  Ошибка: " << e.what() << endl;
    }
    try {
        auto bad = FoodFactory::create("meat", "Нулевой вес", 0, 100);
    } catch (const invalid_argument& e) {
        cout << "  Ошибка: " << e.what() << endl;
    }
    return 0;
}
