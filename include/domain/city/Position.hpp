#pragma once

#include <variant>
#include <cmath>
#include <expected>

#include <domain/city/Intersection.hpp>
#include <domain/city/Road.hpp>

namespace acs::domain {

     enum class RoadPositionError {
          InvalidFraction
     };

     class RoadPosition {
     private:
          RoadId roadId;
          double fraction;

          constexpr RoadPosition(RoadId roadId, double fraction) noexcept : roadId(roadId), fraction(fraction) {}
     public:
          static std::expected<RoadPosition, RoadPositionError> Create(RoadId roadId, double fraction) noexcept {
               if (!std::isfinite(fraction) || fraction <= 0.0 || fraction >= 1.0) {
                    return std::unexpected(RoadPositionError::InvalidFraction);
               }

               return RoadPosition(roadId, fraction);
          }

          constexpr RoadId GetRoadId() const noexcept { return roadId; }
          constexpr double GetFraction() const noexcept { return fraction; }
     };

     using Position = std::variant<RoadPosition, IntersectionId>;
};