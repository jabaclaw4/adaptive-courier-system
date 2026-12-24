#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <utility>

#include "containers/DynamicArray.hpp"
#include "domain/city/Road.hpp"

using acs::containers::DynamicArray;
using namespace acs::domain;

void Check(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "Test failed: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

// считает, сколько объектов сейчас живо
struct Tracker {
    static inline int alive = 0;
    int value;

    explicit Tracker(int value) noexcept : value(value) { ++alive; }
    Tracker(const Tracker& other) noexcept : value(other.value) { ++alive; }
    Tracker(Tracker&& other) noexcept : value(other.value) { ++alive; }
    ~Tracker() { --alive; }
};

void TestGrowthAndLifetime() {
    {
        DynamicArray<Tracker> array;
        Check(array.IsEmpty() && array.GetCapacity() == 0, "New array is empty");

        for (int i = 0; i < 10; ++i) {
            array.PushBack(Tracker{i});
        }
        Check(array.GetSize() == 10, "Size after push");
        Check(Tracker::alive == 10, "Only real elements are alive");

        for (int i = 0; i < 10; ++i) {
            Check(array[i].value == i, "Values survive reallocation");
        }

        array.PopBack();
        Check(Tracker::alive == 9, "PopBack destroys one element");
    }
    Check(Tracker::alive == 0, "Destructor destroys everything");
}

void TestMove() {
    DynamicArray<Tracker> first;
    first.PushBack(Tracker{1});

    DynamicArray<Tracker> second = std::move(first);
    Check(second.GetSize() == 1 && first.IsEmpty(), "Move constructor");

    DynamicArray<Tracker> third;
    third.PushBack(Tracker{2});
    third = std::move(second);
    Check(third.GetSize() == 1 && third[0].value == 1, "Move assignment");
    Check(Tracker::alive == 1, "Old element destroyed on assignment");
}

void TestPushOwnElement() {
    DynamicArray<int> array;
    for (int i = 0; i < 4; ++i) {
        array.PushBack(i + 7);
    }
    array.PushBack(array[0]);   // массив полон, будет расширение
    Check(array[4] == 7, "Push own element during growth");
}

void TestStoresRoads() {
    DynamicArray<Road> roads;

    for (std::uint32_t i = 0; i < 6; ++i) {
        auto road = Road::Create(RoadId{i}, IntersectionId{i}, IntersectionId{i + 1}, 100.0, 10.0);
        Check(road.has_value(), "Road creation");
        roads.PushBack(road.value());
    }

    for (std::uint32_t i = 0; i < 6; ++i) {
        Check(roads[i].GetId() == RoadId{i}, "Road survives reallocation");
    }
}

void TestReserve() {
    DynamicArray<int> array;
    array.Reserve(10);
    Check(array.GetCapacity() == 10 && array.IsEmpty(), "Reserve changes only capacity");

    array.Reserve(5);
    Check(array.GetCapacity() == 10, "Reserve never shrinks");
}

int main() {
    TestGrowthAndLifetime();
    TestMove();
    TestPushOwnElement();
    TestStoresRoads();
    TestReserve();
    std::cout << "All DynamicArray tests passed\n";
}