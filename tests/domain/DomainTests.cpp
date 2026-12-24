
#include <iostream>
#include <type_traits>
#include <cstdint>
#include <cstdlib>
#include <limits>

#include "domain/common/Id.hpp"
#include "domain/city/Intersection.hpp"
#include "domain/city/Road.hpp"
#include "domain/city/Position.hpp"

using namespace acs::domain;

void Check(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "Test failed: "
                  << message << '\n';

        std::exit(EXIT_FAILURE);
    }
}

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
    auto result = Intersection::Create(
        IntersectionId{5},
        100.0,
        200.0
    );

    Check(result.has_value(),
          "Valid intersection creation");

    const Intersection& intersection = result.value();

    Check(intersection.GetId() == IntersectionId{5},
          "Intersection ID");

    Check(intersection.GetX() == 100.0,
          "Intersection X");

    Check(intersection.GetY() == 200.0,
          "Intersection Y");

    static_assert(std::is_copy_assignable_v<Intersection>);
}

void TestRoad() {
    auto result = Road::Create(
        RoadId{0},
        IntersectionId{0},
        IntersectionId{1},
        600.0,
        10.0
    );

    Check(result.has_value(), "Valid road creation");

    const Road& road = result.value();

    Check(road.GetId() == RoadId{0}, "Road ID");
    Check(road.GetFrom() == IntersectionId{0}, "Road start");
    Check(road.GetTo() == IntersectionId{1}, "Road end");
    Check(road.GetLength() == 600.0, "Road length");
    Check(road.GetBaseSpeed() == 10.0, "Road base speed");

    static_assert(std::is_copy_assignable_v<Road>);
}

void CheckInvalidRoad(
    IntersectionId to,
    double length,
    double baseSpeed,
    RoadError expectedError,
    const char* message
) {
    auto result = Road::Create(
        RoadId{0},
        IntersectionId{0},
        to,
        length,
        baseSpeed
    );

    Check(!result.has_value(), message);
    Check(result.error() == expectedError, message);
}

void CheckInvalidRoadPosition(
    double fraction,
    RoadPositionError expectedError,
    const char* message
    ) {
    auto result = RoadPosition::Create(RoadId{3}, fraction);

    Check(!result.has_value(), message);
    Check(result.error() == expectedError, message);

}

void TestInvalidRoad() {
    constexpr double infinity =
        std::numeric_limits<double>::infinity();

    constexpr double nan =
        std::numeric_limits<double>::quiet_NaN();

    CheckInvalidRoad(
        IntersectionId{1}, -600.0, 10.0,
        RoadError::InvalidLength,
        "Negative length"
    );

    CheckInvalidRoad(
        IntersectionId{1}, 0.0, 10.0,
        RoadError::InvalidLength,
        "Zero length"
    );

    CheckInvalidRoad(
        IntersectionId{1}, 600.0, -10.0,
        RoadError::InvalidBaseSpeed,
        "Negative speed"
    );

    CheckInvalidRoad(
        IntersectionId{1}, 600.0, 0.0,
        RoadError::InvalidBaseSpeed,
        "Zero speed"
    );

    CheckInvalidRoad(
        IntersectionId{0}, 600.0, 10.0,
        RoadError::SameEndpoints,
        "Same endpoints"
    );

    CheckInvalidRoad(
        IntersectionId{1}, infinity, 10.0,
        RoadError::InvalidLength,
        "Infinite length"
    );

    CheckInvalidRoad(
        IntersectionId{1}, nan, 10.0,
        RoadError::InvalidLength,
        "NaN length"
    );

    CheckInvalidRoad(
        IntersectionId{1}, 600.0, infinity,
        RoadError::InvalidBaseSpeed,
        "Infinite speed"
    );

    CheckInvalidRoad(
        IntersectionId{1}, 600.0, nan,
        RoadError::InvalidBaseSpeed,
        "NaN speed"
    );
}

void TestPosition() {
    constexpr Position first = IntersectionId{5};

    static_assert(
        std::holds_alternative<IntersectionId>(first)
    );

    static_assert(
        !std::holds_alternative<RoadPosition>(first)
    );

    static_assert(
        std::get<IntersectionId>(first) == IntersectionId{5}
    );

    auto createdRoad = RoadPosition::Create(RoadId{3}, 0.4);
    Check(createdRoad.has_value(), "Valid RoadPosition");

    const Position second = createdRoad.value();

    Check(
        std::holds_alternative<RoadPosition>(second),
        "Position holds RoadPosition"
        );

    const auto& road = std::get<RoadPosition>(second);

    Check(road.GetRoadId() == RoadId{3}, "RoadPosition roadId matches");
    Check(road.GetFraction() == 0.4, "RoadPosition fraction matches");
}

void TestInvalidIntersection() {
    constexpr double infinity =
        std::numeric_limits<double>::infinity();

    constexpr double nan =
        std::numeric_limits<double>::quiet_NaN();

    auto first = Intersection::Create(
        IntersectionId{0}, infinity, 100.0
    );

    Check(!first.has_value() &&
          first.error() ==
              IntersectionError::InvalidCoordinates,
          "Infinite X coordinate");

    auto second = Intersection::Create(
        IntersectionId{0}, 100.0, nan
    );

    Check(!second.has_value() &&
          second.error() ==
              IntersectionError::InvalidCoordinates,
          "NaN Y coordinate");
}

void TestInvalidRoadPosition() {
    constexpr double infinity = std::numeric_limits<double>::infinity();
    constexpr double nan = std::numeric_limits<double>::quiet_NaN();

    CheckInvalidRoadPosition(
    0.0,
    RoadPositionError::InvalidFraction,
    "Zero fraction"
);

CheckInvalidRoadPosition(
    1.0,
    RoadPositionError::InvalidFraction,
    "Fraction equals one"
);

    CheckInvalidRoadPosition(
        -0.1,
        RoadPositionError::InvalidFraction,
        "Negative fraction"
        );
    CheckInvalidRoadPosition(
        1.1,
        RoadPositionError::InvalidFraction,
        "Fraction greater than 1"
    );

    CheckInvalidRoadPosition(
        infinity,
        RoadPositionError::InvalidFraction,
        "Infinite fraction"
    );

    CheckInvalidRoadPosition(
        nan,
        RoadPositionError::InvalidFraction,
        "NaN fraction"
        );
}

int main() {
    TestId();
    TestIntersection();
    TestRoad();
    TestPosition();
    TestInvalidRoad();
    TestInvalidIntersection();
    TestInvalidRoadPosition();

    std::cout << "All domain tests passed\n";

    return 0;
}
