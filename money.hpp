#pragma once

#include <compare>
#include <cstdint>
#include <ostream>
#include <string>

namespace rental
{

    // Значимый класс денежной суммы.
    // Сумма хранится в целых копейках, чтобы избежать погрешностей округления типа double.
    class Money
    {
    private:
        static constexpr std::int64_t KOPECKS_PER_RUBLE = 100;
        static constexpr std::int64_t TWO_DIGIT_THRESHOLD = 10;
        static constexpr std::int64_t PERCENT_DIVISOR = 100;

        std::int64_t m_kopecks{ 0 }; // Общая сумма в копейках

    public:
        // Правило нуля: класс не владеет ресурсами, все спецметоды генерируются компилятором
        Money() = default;
        Money(const Money&) = default;
        Money(Money&&) noexcept = default;
        Money& operator=(const Money&) = default;
        Money& operator=(Money&&) noexcept = default;
        ~Money() = default;

        // Конструктор с explicit запрещает неявное преобразование целых чисел в Money
        explicit Money(std::int64_t rubles, std::int64_t kopecks = 0) noexcept
            : m_kopecks{ rubles * KOPECKS_PER_RUBLE + kopecks }
        {}

        // Фабричный метод для создания суммы напрямую из общего количества копеек
        [[nodiscard]] static Money FromKopecks(std::int64_t totalKopecks) noexcept
        {
            Money result{};
            result.m_kopecks = totalKopecks;
            return result;
        }

        // Возвращает сумму в копейках
        [[nodiscard]] std::int64_t TotalKopecks() const noexcept
        {
            return m_kopecks;
        }

        // Проверяет, является ли сумма отрицательной
        [[nodiscard]] bool IsNegative() const noexcept
        {
            return m_kopecks < 0;
        }

        // Проверяет, равна ли сумма нулю
        [[nodiscard]] bool IsZero() const noexcept
        {
            return m_kopecks == 0;
        }

        // Масштабирует сумму по целому проценту (например, 80 для скидки 20%)
        [[nodiscard]] Money ScaleByPercent(std::uint32_t percent) const noexcept
        {
            return FromKopecks((m_kopecks * static_cast<std::int64_t>(percent)) / PERCENT_DIVISOR);
        }

        // Составные операторы — методы класса: изменяют текущий объект и возвращают *this
        Money& operator+=(Money other) noexcept
        {
            m_kopecks += other.m_kopecks;
            return *this;
        }

        Money& operator-=(Money other) noexcept
        {
            m_kopecks -= other.m_kopecks;
            return *this;
        }

        Money& operator*=(std::int64_t multiplier) noexcept
        {
            m_kopecks *= multiplier;
            return *this;
        }

        // Бинарные арифметические операторы — свободные дружественные функции, выраженные через составные
        friend Money operator+(Money lhs, Money rhs) noexcept
        {
            lhs += rhs;
            return lhs;
        }

        friend Money operator-(Money lhs, Money rhs) noexcept
        {
            lhs -= rhs;
            return lhs;
        }

        friend Money operator*(Money amount, std::int64_t multiplier) noexcept
        {
            amount *= multiplier;
            return amount;
        }

        // Симметричная перегрузка умножения (позволяет писать и 3 * rate, и rate * 3)
        friend Money operator*(std::int64_t multiplier, Money amount) noexcept
        {
            amount *= multiplier;
            return amount;
        }

        // Операторы сравнения C++20: компилятор автоматически генерирует ==, !=, <, <=, >, >=
        [[nodiscard]] bool operator==(const Money&) const = default;
        [[nodiscard]] auto operator<=>(const Money&) const = default;

        // Форматирует денежную сумму в строку вида "1500,00 rub."
        [[nodiscard]] std::string ToString() const
        {
            const std::int64_t absKopecks = m_kopecks < 0 ? -m_kopecks : m_kopecks;
            const std::int64_t rubles = absKopecks / KOPECKS_PER_RUBLE;
            const std::int64_t kopecks = absKopecks % KOPECKS_PER_RUBLE;

            std::string result{};
            if (m_kopecks < 0)
            {
                result += "-";
            }

            result += std::to_string(rubles);
            result += ",";
            if (kopecks < TWO_DIGIT_THRESHOLD)
            {
                result += "0";
            }
            result += std::to_string(kopecks);
            result += " rub.";

            return result;
        }

        // Оператор вывода в поток
        friend std::ostream& operator<<(std::ostream& out, Money money)
        {
            return out << money.ToString();
        }
    };

} // namespace rental