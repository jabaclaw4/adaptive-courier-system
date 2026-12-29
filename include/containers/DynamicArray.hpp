#pragma once

#include <cassert>
#include <cstddef>
#include <limits>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

namespace acs::containers {

    template <typename T>
    class DynamicArray {
        static_assert(std::is_nothrow_move_constructible_v<T>, "DynamicArray requires a noexcept move constructor");

    private:
        T* data = nullptr;
        std::size_t size = 0;
        std::size_t capacity = 0;

        static T* Allocate(std::size_t count) {//фабричная функция
            if (count > std::numeric_limits<std::size_t>::max() / sizeof (T)) {
                throw std::bad_array_new_length{};
            }
            void* memory = ::operator new(count * sizeof(T), std::align_val_t{alignof(T)});
            return static_cast<T*>(memory);
        }

        static void Deallocate(T* memory) noexcept {
            ::operator delete(memory, std::align_val_t{alignof(T)});
        }

        void DestroyElements() noexcept {
            while (size > 0) {
                PopBack();
            }
        }

    public:
        DynamicArray() noexcept = default;

        ~DynamicArray() {
            DestroyElements();
            Deallocate(data);
        }

        DynamicArray(const DynamicArray&) = delete;
        DynamicArray& operator=(const DynamicArray&) = delete;

        DynamicArray(DynamicArray&& other) noexcept : data(std::exchange(other.data, nullptr)), size(std::exchange(other.size, 0)), capacity(std::exchange(other.capacity, 0)) {}
        DynamicArray& operator=(DynamicArray&& other) noexcept {
            if (this != &other) {
                DestroyElements();
                Deallocate(data);
                data = std::exchange(other.data, nullptr);
                size = std::exchange(other.size, 0);
                capacity = std::exchange(other.capacity, 0);
            }
            return *this;
        }

        void Reserve(std::size_t newCapacity) {
            if (newCapacity <= capacity) return;

            T* newData = Allocate(newCapacity);
            for (std::size_t i = 0; i < size; ++i) {
                std::construct_at(newData + i, std::move(data[i]));
                std::destroy_at(data + i);
            }
            Deallocate(data);
            data = newData;
            capacity = newCapacity;
        }

        void PushBack(T value) {
            if (size == capacity) Reserve(capacity == 0 ? 4 : capacity * 2);

            std::construct_at(data + size, std::move(value));
            ++size;
        }

        void PopBack() noexcept {
            assert(size > 0);
            --size;
            std::destroy_at(data + size);
        }

        T& operator[](std::size_t index) noexcept {
            assert(index < size);
            return data[index];
        }

        const T& operator[](std::size_t index) const noexcept {
            assert(index < size);
            return data[index];
        }

        std::size_t GetSize() const noexcept {return size;}
        std::size_t GetCapacity() const noexcept { return  capacity;}
        bool IsEmpty() const noexcept {return size == 0;}
    };
}



































