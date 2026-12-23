#pragma once

#include <cmath>
#include <expected>

#include "domain/common/Id.hpp"

//IntersectionId также может быть невалидным но это проверяет City аналогичная ситуация в Position с RoadId

namespace acs::domain {
    struct IntersectionTag;

    using IntersectionId = Id<IntersectionTag>;

    enum class IntersectionError {
        InvalidCoordinates
    };

    class Intersection {
    private:
        IntersectionId id;
        double x;
        double y;

        constexpr Intersection(IntersectionId id, double x, double y) noexcept : id(id), x(x), y(y) {}
    public:
        static std::expected<Intersection, IntersectionError> Create(IntersectionId id, double x, double y) noexcept {
            if (!std::isfinite(x) || !std::isfinite(y)) {
                return std::unexpected(IntersectionError::InvalidCoordinates);
            }

            return Intersection{ id, x, y };

        }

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