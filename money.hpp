#pragma once

#include <compare>
#include <cstdint>
#include <ostream>

namespace rental
{

    inline constexpr std::int64_t kKopecksPerRuble = 100;
    inline constexpr int kTwoDigitKopeckThreshold = 10;

    class Money
    {
    private:
        std::int64_t m_kopecks{ 0 };

    public:
        Money() = default;

        explicit Money(std::int64_t rubles, int kopecks = 0)
            : m_kopecks{ rubles * kKopecksPerRuble + kopecks }
        {}

        [[nodiscard]] std::int64_t TotalKopecks() const noexcept
        {
            return m_kopecks;
        }

        // Составные операторы — методы: меняют левый объект и возвращают *this
        Money& operator+=(Money other) noexcept
        {
            m_kopecks += other.m_kopecks;
            return *this;
        }

        Money& operator*=(int multiplier) noexcept
        {
            m_kopecks *= multiplier;
            return *this;
        }

        // Бинарные арифметические операторы — свободные функции через составные
        friend Money operator+(Money lhs, Money rhs) noexcept
        {
            lhs += rhs;
            return lhs;
        }

        friend Money operator*(Money amount, int multiplier) noexcept
        {
            amount *= multiplier;
            return amount;
        }

        // Симметричная перегрузка, чтобы работало и 3 * fine, и fine * 3
        friend Money operator*(int multiplier, Money amount) noexcept
        {
            amount *= multiplier;
            return amount;
        }

        // Равенство и трёхстороннее сравнение («космический корабль»)
        bool operator==(const Money&) const = default;
        auto operator<=>(const Money&) const = default;

        friend std::ostream& operator<<(std::ostream& out, Money money)
        {
            const long long absKopecks = money.m_kopecks < 0 ? -money.m_kopecks : money.m_kopecks;
            const char* sign = money.m_kopecks < 0 ? "-" : "";
            const long long rubles = absKopecks / kKopecksPerRuble;
            const long long kopecks = absKopecks % kKopecksPerRuble;

            return out << sign << rubles << ","
                << (kopecks < kTwoDigitKopeckThreshold ? "0" : "") << kopecks << " rub.";
        }

    };
} // namespace rental