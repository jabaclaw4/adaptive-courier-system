#include <iostream>
#include <type_traits>
#include <cstdint>

#include "domain/common/Id.hpp"
#include "domain/city/Intersection.hpp"
#include "domain/city/Road.hpp"

using namespace acs::domain;

void TestId() {
    static_assert(!std::is_same_v<IntersectionId, RoadId>);

    static_assert(sizeof(IntersectionId) ==
                  sizeof(std::uint32_t));

    static_assert(!std::is_convertible_v<
                  std::uint32_t, IntersectionId>);

    constexpr IntersectionId a{5};
    constexpr IntersectionId b{10};

    static_assert(a.GetValue() == 5);
    static_assert(a == IntersectionId{5});
    static_assert(a != b);

    static_assert(std::is_copy_assignable_v<IntersectionId>);
}

void TestIntersection() {
    constexpr Intersection intersection{
        IntersectionId{5},
        100.0,
        200.0
    };

    static_assert(intersection.GetId() == IntersectionId{5});
    static_assert(intersection.GetX() == 100.0);
    static_assert(intersection.GetY() == 200.0);
}

void TestRoad() {
    constexpr Road road{
        RoadId{0},
        IntersectionId{0},
        IntersectionId{1},
        600.0,
        10.0
    };

    static_assert(road.GetId() == RoadId{0});
    static_assert(road.GetFrom() == IntersectionId{0});
    static_assert(road.GetTo() == IntersectionId{1});
    static_assert(road.GetLength() == 600.0);
    static_assert(road.GetBaseSpeed() == 10.0);

    static_assert(std::is_copy_assignable_v<Road>);
}

int main() {
    TestId();
    TestIntersection();
    TestRoad();

    std::cout << "All domain tests passed\n";

    return 0;
}