#pragma once

#include <cstdint>
#include <ostream>
#include <string>
#include <string_view>

namespace rental
{

    // Клиент пункта проката (физическое лицо — арендатор транспортного средства)
    class Client
    {
    private:
        std::uint64_t m_id{ 0 };                // Уникальный идентификатор клиента
        std::string m_fullName{};               // ФИО клиента
        std::uint32_t m_age{ 0 };               // Возраст клиента в полных годах
        std::uint32_t m_driverExperienceYears{ 0 }; // Водительский стаж в годах

    public:
        // Конструктор с проверкой корректности данных клиента
        Client(std::uint64_t id, std::string_view fullName, std::uint32_t age,
            std::uint32_t driverExperienceYears);

        // Создание клиента без параметров запрещено
        Client() = delete;
        Client(const Client&) = default;
        Client(Client&&) noexcept = default;
        Client& operator=(const Client&) = default;
        Client& operator=(Client&&) noexcept = default;
        ~Client() = default;

        // Геттеры атрибутов клиента
        [[nodiscard]] std::uint64_t GetId() const noexcept
        {
            return m_id;
        }

        [[nodiscard]] std::string_view GetFullName() const noexcept
        {
            return m_fullName;
        }

        [[nodiscard]] std::uint32_t GetAge() const noexcept
        {
            return m_age;
        }

        [[nodiscard]] std::uint32_t GetDriverExperienceYears() const noexcept
        {
            return m_driverExperienceYears;
        }

        // Обновляет водительский стаж с проверкой инварианта (стаж не больше возраста)
        void UpdateDriverExperience(std::uint32_t newExperienceYears);

        // Формирует текстовое представление профиля клиента
        [[nodiscard]] std::string Describe() const;

        // Сравнение клиентов по идентификатору
        [[nodiscard]] bool operator==(const Client& other) const noexcept
        {
            return m_id == other.m_id;
        }
    };

    // Оператор вывода клиента в поток
    std::ostream& operator<<(std::ostream& out, const Client& client);

} // namespace rental