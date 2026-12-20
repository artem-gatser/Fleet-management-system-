#pragma once

#include "base_vehicle.hpp"

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

namespace rental
{

    // Грузовой автомобиль — ТС повышенной грузоподъёмности.
    // Правило 1: выдаётся только клиентам с водительским стажем не менее 3 лет.
    class Truck final : public BaseVehicle
    {
    private:
        static constexpr std::uint32_t MIN_DRIVER_EXPERIENCE_YEARS = 3;    // Минимальный стаж (лет)
        static constexpr std::int64_t BASE_SERVICE_RUBLES = 5000; // Базовая стоимость ТО грузовика
        static constexpr double KOPECKS_PER_TON = 120000.0; // 1200 руб. за тонну в копейках

        double m_loadCapacityTons{ 5.0 }; // Грузоподъёмность в тоннах

    protected:
        // Переопределённый шаг шаблонного метода: проверка правила стажа вождения (>= 3 лет)
        void ValidateSpecificRentRules(const Client& client) const override;

    public:
        // Конструктор с валидацией грузоподъёмности
        Truck(std::string_view model, double mileageKm, Money dailyRate, double loadCapacityTons);

        Truck() = delete;
        Truck(const Truck&) = default;
        Truck(Truck&&) noexcept = default;
        Truck& operator=(const Truck&) = default;
        Truck& operator=(Truck&&) noexcept = default;
        ~Truck() override = default;

        // Возвращает минимально необходимый стаж для аренды грузового авто
        [[nodiscard]] static constexpr std::uint32_t GetRequiredExperienceYears() noexcept
        {
            return MIN_DRIVER_EXPERIENCE_YEARS;
        }

        // Возвращает грузоподъёмность в тоннах
        [[nodiscard]] double GetLoadCapacityTons() const noexcept
        {
            return m_loadCapacityTons;
        }

        // Реализация полиморфного интерфейса BaseVehicle
        [[nodiscard]] std::unique_ptr<BaseVehicle> Clone() const override;
        [[nodiscard]] std::string_view GetKind() const noexcept override;
        [[nodiscard]] Money CalculateServiceCost() const override;
        [[nodiscard]] std::string Describe() const override;
    };

} // namespace rental