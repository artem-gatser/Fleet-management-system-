#pragma once

#include "money.hpp"

#include <cstdint>
#include <ostream>
#include <string>
#include <string_view>

namespace rental
{

    // Запись о проведённом техническом обслуживании транспортного средства.
    // Является частью сущности BaseVehicle (отношение композиции).
    class MaintenanceRecord
    {
    private:
        std::uint64_t m_id{ 0 };         // Уникальный идентификатор записи о ТО
        std::string m_workDescription{}; // Описание выполненных работ (без детализации запчастей)
        Money m_cost{};                  // Общая стоимость проведения ТО
        std::string m_date{};            // Дата проведения работ (например, "2026-12-17")

    public:
        // Конструктор с валидацией входных параметров
        MaintenanceRecord(std::uint64_t id, std::string_view workDescription, Money cost, std::string_view date);

        // Создание пустой невалидной записи запрещено; копирование и перемещение разрешены (правило нуля)
        MaintenanceRecord() = delete;
        MaintenanceRecord(const MaintenanceRecord&) = default;
        MaintenanceRecord(MaintenanceRecord&&) noexcept = default;
        MaintenanceRecord& operator=(const MaintenanceRecord&) = default;
        MaintenanceRecord& operator=(MaintenanceRecord&&) noexcept = default;
        ~MaintenanceRecord() = default;

        // Геттеры полей записи о ТО
        [[nodiscard]] std::uint64_t GetId() const noexcept
        {
            return m_id;
        }

        [[nodiscard]] std::string_view GetDescription() const noexcept
        {
            return m_workDescription;
        }

        [[nodiscard]] Money GetCost() const noexcept
        {
            return m_cost;
        }

        [[nodiscard]] std::string_view GetDate() const noexcept
        {
            return m_date;
        }

        // Формирует краткое текстовое описание записи о ТО
        [[nodiscard]] std::string Describe() const;

        // Сравнение записей по идентификатору
        [[nodiscard]] bool operator==(const MaintenanceRecord& other) const noexcept
        {
            return m_id == other.m_id;
        }
    };

    // Оператор вывода записи о ТО в поток
    std::ostream& operator<<(std::ostream& out, const MaintenanceRecord& record);

} // namespace rental