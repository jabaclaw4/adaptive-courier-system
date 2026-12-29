#pragma once

#include <cassert>
#include <cstddef>

#include "containers/DynamicArray.hpp"
#include "domain/city/Road.hpp"

namespace std::domain {
    enum class AdjacencyDirection {
        Outgoing,
        Incoming
    };

    class RoadIdRange {
        private:
        const RoadId* first;
        std::size_t size;

        public:
        constexpr RoadIdRange(const RoadId* first, std::size_t size) noexcept : first(first), size(size) {}
        constexpr std::size_t GetSize() const noexcept { return size; }
        constexpr bool IsEmpty() const noexcept { return size == 0; }

        constexpr RoadId operator[](std::size_t index) const noexcept {
            assert(index < GetSize());
            return first[index];
        }
    };

    class Adjacency {
        private:
        acs::containers::DynamicArray<std::size_t> offsets;
        acs::containers::DynamicArray<RoadId> roadIds;
        static std::size_t GetKey(const acs::domain::Road& road, AdjacencyDirection direction) noexcept {
            const acs::domain::IntersectionId id = direction == AdjacencyDirection::Outgoing ? road.GetFrom() : road.GetTo();
            return id.GetValue();
        }

        public:
        Adjacency() noexcept = default;
        static Adjacency Build(std::size_t vertexCount, const acs::containers::DynamicArray<acs::domain::Road>& roads, AdjacencyDirection direction) {
            Adjacency result;
            result.offsets.Reserve(vertexCount + 1);
            for (std::size_t index = 0; index <= vertexCount; ++index) {
                result.offsets.PushBack(0);
            }

            for (std::size_t index = 0; index < roads.GetSize(); ++index) {
                const std::size_t key = GetKey(roads[index], direction);
                assert(key < vertexCount);
                ++result.offsets[key + 1];
            }

            for (std::size_t index = 1; index <= vertexCount; ++index) {
                result.offsets[index] += result.offsets[index - 1];
            }

            acs::containers::DynamicArray<std::size_t> next;
            next.Reserve(vertexCount);
            for (std::size_t index = 0; index < vertexCount; ++index) {
                next.PushBack(result.offsets[index]);
            }

            result.roadIds.Reserve(roads.GetSize());
            for (std::size_t index = 0; index < roads.GetSize(); ++index) {
                result.roadIds.PushBack(acs::domain::RoadId{0});
            }

            for (std::size_t index = 0; index < roads.GetSize(); ++index) {
                const std::size_t key = GetKey(roads[index], direction);
                result.roadIds[next[key]] = roads[index].GetId();
                ++next[key];
            }

            return result;
        }

        RoadIdRange GetRoads(std::size_t vertex) const noexcept {
            assert(vertex + 1 < offsets.GetSize());
            const std::size_t begin = offsets[vertex];
            const std::size_t count = offsets[vertex + 1] - begin;
            if (count == 0) {
                return RoadIdRange{nullptr, 0};
            }
            return RoadIdRange{&roadIds[begin], count};
        }
    };
}