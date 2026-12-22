#pragma once

#include "domain/common/Id.hpp"

namespace acs::domain {
    struct IntersectionTag;

    using IntersectionId = Id<IntersectionTag>;

    class Intersection {
    private:
        IntersectionId id;
        double x;
        double y;
    public:
        constexpr Intersection(IntersectionId id, double x, double y) noexcept : id(id), x(x), y(y) {}

        constexpr IntersectionId GetId() const noexcept {
            return id;
        }

        constexpr double GetX() const noexcept {
            return x;
        }

        constexpr double GetY() const noexcept {
            return y;
        }
    };
}