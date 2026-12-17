#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>

using namespace std;

// Абстрактный базовый класс "Здание"
class Building {
protected:
    string title;
    int floors;

public:
    // Статический счётчик всех созданных и ещё не удалённых объектов Building
    static int totalBuildings;

    // Конструктор: сохраняет название и этажность, увеличивает счётчик объектов
    Building(const string& t, int fl) : title(t), floors(fl) {
        totalBuildings++;
    }

    // Конструктор копирования: нужен для clone(), также увеличивает счётчик
    Building(const Building& other) : title(other.title), floors(other.floors) {
        totalBuildings++;
    }

    // Виртуальный деструктор: уменьшает счётчик при удалении объекта
    virtual ~Building() {
        totalBuildings--;
    }

    // Чисто виртуальные методы: каждый тип здания считает площадь и объём по-своему
    virtual double getArea() const = 0;
    virtual double getVolume() const = 0;

    // Виртуальный метод клонирования: создаёт копию конкретного объекта-наследника
    virtual unique_ptr<Building> clone() const = 0;

    // Вычисляет стоимость строительства по площади и цене за квадратный метр
    double buildCost(double pricePerSqM) const {
        return getArea() * pricePerSqM;
    }

    // Выводит всю информацию о здании и рассчитанную стоимость
    virtual void printInfo(double pricePerSqM) const {
        cout << "Здание: " << title
             << " | Этажей: " << floors
             << " | Площадь: " << getArea() << " м^2"
             << " | Объём: " << getVolume() << " м^3"
             << " | Стоимость: " << buildCost(pricePerSqM) << " руб.\n";
    }
};

// Инициализация статического поля вне класса
int Building::totalBuildings = 0;

// Производный класс: Жилой дом
class House : public Building {
private:
    double length;
    double width;
    double floorHeight;

public:
    // Конструктор дома с размерами одного этажа и высотой потолков
    House(const string& t, int fl, double l, double w, double h)
        : Building(t, fl), length(l), width(w), floorHeight(h) {}

    // Считает общую площадь всех этажей дома
    double getArea() const override {
        return length * width * floors;
    }

    // Считает общий объём всех этажей дома
    double getVolume() const override {
        return length * width * floorHeight * floors;
    }

    // Создаёт и возвращает копию текущего дома
    unique_ptr<Building> clone() const override {
        return make_unique<House>(*this);
    }
};

// Производный класс: Склад
class Warehouse : public Building {
private:
    double baseArea;
    double ceilingHeight;

public:
    // Конструктор одноэтажного склада с заданной площадью и высотой потолков
    Warehouse(const string& t, double area, double h)
        : Building(t, 1), baseArea(area), ceilingHeight(h) {}

    // Возвращает площадь склада
    double getArea() const override {
        return baseArea;
    }

    // Считает объём склада как произведение площади на высоту потолка
    double getVolume() const override {
        return baseArea * ceilingHeight;
    }

    // Создаёт и возвращает копию текущего склада
    unique_ptr<Building> clone() const override {
        return make_unique<Warehouse>(*this);
    }
};

// Фабрика объектов: создаёт здания по строковому названию типа
class BuildingFactory {
public:
    // Возвращает умный указатель на созданное здание или бросает исключение, если тип неизвестен
    static unique_ptr<Building> createBuilding(const string& kind, const string& title) {
        if (kind == "house") {
            return make_unique<House>(title, 2, 10.0, 8.0, 3.0);
        }
        if (kind == "warehouse") {
            return make_unique<Warehouse>(title, 250.0, 6.0);
        }
        throw invalid_argument("Неизвестный тип здания: " + kind);
    }
};

// Точка входа: демонстрация фабрики, полиморфизма, клонирования и статического счётчика
int main() {
    setlocale(LC_ALL, "ru");

    vector<unique_ptr<Building>> buildings;

    // Создаём объекты через фабрику
    buildings.push_back(BuildingFactory::createBuilding("house", "Жилой дом"));
    buildings.push_back(BuildingFactory::createBuilding("warehouse", "Склад №1"));

    // Клонируем первый объект полиморфно (через указатель на базовый класс)
    buildings.push_back(buildings[0]->clone());

    double pricePerSqM = 45000.0;
    cout << "=== Список зданий ===\n";
    for (const auto& b : buildings) {
        b->printInfo(pricePerSqM);
    }

    cout << "\nВсего активных объектов Building: " << Building::totalBuildings << "\n";

    return 0;
}