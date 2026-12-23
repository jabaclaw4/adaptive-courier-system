#pragma once

#include <expected>
#include <cmath>

#include "domain/city/Intersection.hpp"

namespace acs::domain {
    struct RoadTag;
    using RoadId = Id<RoadTag>;

    enum class RoadError {
        InvalidLength,
        InvalidBaseSpeed,
        SameEndpoints
    };

    class Road {
    private:
        RoadId id;
        IntersectionId from;
        IntersectionId to;
        double length;
        double baseSpeed;

        constexpr Road(RoadId id, IntersectionId from, IntersectionId to, double length, double baseSpeed) noexcept : id(id), from(from), to(to), length(length), baseSpeed(baseSpeed) {}

    public:
        static std::expected<Road, RoadError> Create(RoadId id, IntersectionId from, IntersectionId to, double length, double baseSpeed) noexcept {
            if (!std::isfinite(length) || length <= 0.0) {
                return std::unexpected(
                    RoadError::InvalidLength
                );
            }

            if (!std::isfinite(baseSpeed) || baseSpeed <= 0.0) {
                return std::unexpected(
                    RoadError::InvalidBaseSpeed
                    );
            }

            if (from == to) {
                return std::unexpected(
                    RoadError::SameEndpoints
                    );
            }

            return Road{ id, from, to, length, baseSpeed };
        }

        constexpr RoadId GetId() const noexcept { return id; }

        constexpr IntersectionId GetFrom() const noexcept { return from; }

        constexpr IntersectionId GetTo() const noexcept { return to; }

        constexpr double GetLength() const noexcept { return length; }

        constexpr double GetBaseSpeed() const noexcept { return baseSpeed; }
    };
}