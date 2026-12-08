#pragma once

#include "IRentable.hpp"
#include <concepts>
#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace rental
{
    template <typename T>
        requires std::derived_from<T, IRentable>
    class RentalCatalog
    {
    private:
        std::string m_name{};
        std::vector<std::unique_ptr<T>> m_items{};

    public:
        explicit RentalCatalog(std::string_view name)
            : m_name{ name }
        {}

        // Нешаблонные методы (используют параметр класса T)
        void Add(std::unique_ptr<T> item)
        {
            m_items.push_back(std::move(item));
        }

        [[nodiscard]] std::size_t Size() const noexcept
        {
            return m_items.size();
        }

        [[nodiscard]] std::size_t CountAvailable() const
        {
            std::size_t availableCount = 0;
            for (const auto& item : m_items)
            {
                if (item && item->IsAvailableForRent())
                {
                    ++availableCount;
                }
            }
            return availableCount;
        }

        std::vector<std::unique_ptr<T>> ReleaseAll()
        {
            return std::exchange(m_items, {});
        }

        // Шаблонный метод со своим параметром типа U, производным от T
        template <typename U>
            requires std::derived_from<U, T>
        void TakeAllFrom(RentalCatalog<U>& source)
        {
            for (auto& item : source.ReleaseAll())
            {
                Add(std::move(item));
            }
        }
    };
} // namespace rental