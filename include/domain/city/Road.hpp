#pragma once

#include "domain/city/Intersection.hpp"

namespace acs::domain {
    struct RoadTag;
    using RoadId = Id<RoadTag>;

    class Road {
    private:
        RoadId id;
        IntersectionId from;
        IntersectionId to;
        double length;
        double baseSpeed;

    public:
        constexpr Road(RoadId id, IntersectionId from, IntersectionId to, double length, double baseSpeed) noexcept : id(id), from(from), to(to), length(length), baseSpeed(baseSpeed) {}

        constexpr RoadId GetId() const noexcept { return id; }

        constexpr IntersectionId GetFrom() const noexcept { return from; }

        constexpr IntersectionId GetTo() const noexcept { return to; }

        constexpr double GetLength() const noexcept { return length; }

        constexpr double GetBaseSpeed() const noexcept { return baseSpeed; }
    };
}