#include <iostream> // Ввод и вывод данных
#include <string> // Работа со строками
#include <vector> // Хранение списка блюд
#include <memory> // Использование умных указателей
#include <locale> // Настройка локали

using namespace std; // Подключение стандартного пространства имён

class Food { // Базовый класс еды
protected: // Доступ для наследников
    string name; // Название блюда
    double weight; // Вес блюда в граммах
    double caloriesPer100g; // Калорийность на 100 граммов
    static int objectCount; // Общий счётчик объектов

public: // Публичная часть класса
    Food(const string& n, double w, double c) // Конструктор еды
        : name(n), weight(w), caloriesPer100g(c) { // Заполнение полей
        objectCount++; // Увеличение счётчика
    } // Конец конструктора

    Food(const Food& other) // Конструктор копирования
        : name(other.name), weight(other.weight), caloriesPer100g(other.caloriesPer100g) { // Копирование полей
        objectCount++; // Учёт новой копии
    } // Конец конструктора копирования

    virtual ~Food() { // Виртуальный деструктор
        objectCount--; // Уменьшение счётчика
    } // Конец деструктора

    virtual double calculateCalories() const { // Метод расчёта калорий
        return weight * caloriesPer100g / 100.0; // Расчёт калорийности блюда
    } // Конец расчёта

    virtual void cook() const = 0; // Абстрактный метод приготовления
    virtual unique_ptr<Food> clone() const = 0; // Абстрактный метод копирования

    virtual void printInfo() const { // Метод вывода данных
        cout << "Название: " << name << endl; // Вывод названия
        cout << "Вес: " << weight << " г" << endl; // Вывод веса
        cout << "Калорийность: " << calculateCalories() << " ккал" << endl; // Вывод калорий
    } // Конец вывода данных

    static int getObjectCount() { // Метод получения счётчика
        return objectCount; // Возврат количества объектов
    } // Конец метода
}; // Конец базового класса

int Food::objectCount = 0; // Начальное значение счётчика

class Salad : public Food { // Класс салата наследует Food
private: // Закрытая часть класса
    bool hasMayonnaise; // Наличие майонеза

public: // Публичная часть класса
    Salad(const string& n, double w, double c, bool mayonnaise) // Конструктор салата
        : Food(n, w, c), hasMayonnaise(mayonnaise) {} // Передача данных базовому классу

    void cook() const override { // Приготовление салата
        cout << "Готовим салат: нарезаем ингредиенты и смешиваем их." << endl; // Вывод способа приготовления
        cout << (hasMayonnaise ? "Добавляем майонез." : "Заправляем салат без майонеза.") << endl; // Вывод заправки
    } // Конец приготовления

    unique_ptr<Food> clone() const override { // Копирование салата
        return make_unique<Salad>(*this); // Создание копии объекта
    } // Конец копирования

    void printInfo() const override { // Вывод информации о салате
        cout << "\n--- Салат ---" << endl; // Название типа блюда
        Food::printInfo(); // Вызов метода базового класса
        cout << "Майонез: " << (hasMayonnaise ? "есть" : "нет") << endl; // Вывод наличия майонеза
    } // Конец вывода
}; // Конец класса салата

class Soup : public Food { // Класс супа наследует Food
private: // Закрытая часть класса
    int cookingMinutes; // Время приготовления

public: // Публичная часть класса
    Soup(const string& n, double w, double c, int minutes) // Конструктор супа
        : Food(n, w, c), cookingMinutes(minutes) {} // Заполнение полей супа

    void cook() const override { // Приготовление супа
        cout << "Готовим суп: варим " << cookingMinutes << " минут." << endl; // Вывод времени варки
    } // Конец приготовления

    unique_ptr<Food> clone() const override { // Копирование супа
        return make_unique<Soup>(*this); // Создание копии супа
    } // Конец копирования

    void printInfo() const override { // Вывод информации о супе
        cout << "\n--- Суп ---" << endl; // Название типа блюда
        Food::printInfo(); // Вызов метода базового класса
        cout << "Время приготовления: " << cookingMinutes << " мин." << endl; // Вывод времени
    } // Конец вывода
}; // Конец класса супа

class Dessert : public Food { // Класс десерта наследует Food
private: // Закрытая часть класса
    bool needsBaking; // Необходимость выпекания

public: // Публичная часть класса
    Dessert(const string& n, double w, double c, bool baking) // Конструктор десерта
        : Food(n, w, c), needsBaking(baking) {} // Заполнение полей десерта

    void cook() const override { // Приготовление десерта
        cout << (needsBaking ? "Готовим десерт: смешиваем ингредиенты и выпекаем." : "Готовим десерт: смешиваем ингредиенты и охлаждаем.") << endl; // Вывод способа приготовления
    } // Конец приготовления

    unique_ptr<Food> clone() const override { // Копирование десерта
        return make_unique<Dessert>(*this); // Создание копии десерта
    } // Конец копирования

    void printInfo() const override { // Вывод информации о десерте
        cout << "\n--- Десерт ---" << endl; // Название типа блюда
        Food::printInfo(); // Вызов метода базового класса
        cout << "Выпекание: " << (needsBaking ? "требуется" : "не требуется") << endl; // Вывод необходимости выпекания
    } // Конец вывода
}; // Конец класса десерта

class FoodFactory { // Фабрика создания еды
public: // Публичная часть фабрики
    static unique_ptr<Food> createFood(int choice) { // Метод выбора блюда
        if (choice == 1) return make_unique<Salad>("Овощной салат", 250, 80, false); // Создание салата
        if (choice == 2) return make_unique<Soup>("Куриный суп", 350, 60, 40); // Создание супа
        if (choice == 3) return make_unique<Dessert>("Шоколадный кекс", 120, 420, true); // Создание десерта
        return nullptr; // Возврат пустого указателя при ошибке
    } // Конец метода фабрики
}; // Конец фабрики

int main() { // Главная функция программы
    setlocale(LC_ALL, ""); // Настройка русского текста
    cout << "=== ЛАБОРАТОРНАЯ РАБОТА №16 ===" << endl; // Вывод названия работы
    cout << "Вариант 10. Тема: Еда" << endl; // Вывод варианта

    vector<unique_ptr<Food>> foods; // Создание списка блюд
    foods.push_back(FoodFactory::createFood(1)); // Добавление салата
    foods.push_back(FoodFactory::createFood(2)); // Добавление супа
    foods.push_back(FoodFactory::createFood(3)); // Добавление десерта

    cout << "\nКоличество объектов: " << Food::getObjectCount() << endl; // Вывод количества объектов

    for (const auto& food : foods) { // Перебор блюд
        food->printInfo(); // Вывод информации о блюде
        food->cook(); // Вызов приготовления блюда
    } // Конец цикла

    cout << "\n=== Клонирование первого блюда ===" << endl; // Заголовок копирования
    unique_ptr<Food> copiedFood = foods[0]->clone(); // Создание копии первого блюда
    copiedFood->printInfo(); // Вывод информации о копии

    cout << "\nКоличество объектов после клонирования: " << Food::getObjectCount() << endl; // Вывод обновлённого счётчика
    return 0; // Завершение программы
} // Конец главной функции
