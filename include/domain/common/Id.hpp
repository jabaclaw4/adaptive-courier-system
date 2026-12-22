#pragma once

#include <cstdint>

namespace acs::domain{

    template <typename Tag>
    class Id {
    private:
        std::uint32_t value;
    public:
        explicit constexpr Id(std::uint32_t value) noexcept : value(value) {}
        [[nodiscard]] constexpr std::uint32_t GetValue() const noexcept {
            return value;
        }

        constexpr bool operator==(const Id& other) const noexcept = default;
    };


}
