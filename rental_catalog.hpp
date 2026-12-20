#pragma once

#include "i_rentable.hpp"
#include "rental_exceptions.hpp"

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace rental
{

    // Шаблонный класс каталога арендуемых объектов (ЛР 6).
    // Концепт std::derived_from гарантирует на этапе компиляции реализацию контракта IRentable.
    template <typename T>
        requires std::derived_from<T, IRentable>
    class RentalCatalog
    {
    private:
        std::string m_name{};                   // Название каталога
        std::vector<std::shared_ptr<T>> m_items{}; // Хранилище объектов с разделяемым владением

    public:
        explicit RentalCatalog(std::string_view name)
            : m_name{ name }
        {
            if (m_name.empty())
            {
                throw InvalidRentalParameterException{ "catalog name must not be empty" };
            }
        }

        RentalCatalog() = delete;
        RentalCatalog(const RentalCatalog&) = delete;
        RentalCatalog& operator=(const RentalCatalog&) = delete;
        RentalCatalog(RentalCatalog&&) noexcept = default;
        RentalCatalog& operator=(RentalCatalog&&) noexcept = default;
        ~RentalCatalog() = default;

        // Возвращает название каталога
        [[nodiscard]] std::string_view GetName() const noexcept
        {
            return m_name;
        }

        // Добавляет объект в каталог с проверкой на nullptr
        void Add(std::shared_ptr<T> item)
        {
            if (!item)
            {
                throw InvalidRentalParameterException{ "cannot add null item to catalog" };
            }

            m_items.push_back(std::move(item));
        }

        // Количество элементов в каталоге
        [[nodiscard]] std::size_t Size() const noexcept
        {
            return m_items.size();
        }

        // Проверяет, пуст ли каталог
        [[nodiscard]] bool IsEmpty() const noexcept
        {
            return m_items.empty();
        }

        // Индексированный доступ с проверкой границ через at()
        [[nodiscard]] T& operator[](std::size_t index)
        {
            return *m_items.at(index);
        }

        [[nodiscard]] const T& operator[](std::size_t index) const
        {
            return *m_items.at(index);
        }

        // Возвращает неизменяемое окно std::span на все элементы каталога
        [[nodiscard]] std::span<const std::shared_ptr<T>> Items() const noexcept
        {
            return m_items;
        }

        // Подсчитывает количество доступных для аренды объектов с помощью std::ranges::count_if
        [[nodiscard]] std::size_t CountAvailable() const
        {
            return static_cast<std::size_t>(std::ranges::count_if(m_items, [](const auto& item) {
                return item && item->IsAvailableForRent();
                }));
        }

        // Передаёт владение всеми элементами наружу и очищает текущий каталог
        [[nodiscard]] std::vector<std::shared_ptr<T>> ReleaseAll()
        {
            return std::exchange(m_items, {});
        }

        // Шаблонный метод со своим параметром U (производным от T): переносит элементы из более узкого каталога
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