#pragma once

#include "base_vehicle.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace rental
{

    // Легковой автомобиль — транспортное средство для перевозки пассажиров и багажа
    class Car final : public BaseVehicle
    {
    private:
        static constexpr std::int64_t BASE_SERVICE_RUBLES = 3000; // Базовая стоимость ТО легкового авто
        static constexpr std::int64_t RUBLES_PER_SEAT = 500;  // Надбавка за каждое пассажирское место

        int m_passengerCapacity{ 4 }; // Количество пассажирских мест

    public:
        // Конструктор с валидацией вместимости
        Car(std::string_view model, double mileageKm, Money dailyRate, int passengerCapacity);

        Car() = delete;
        Car(const Car&) = default;
        Car(Car&&) noexcept = default;
        Car& operator=(const Car&) = default;
        Car& operator=(Car&&) noexcept = default;
        ~Car() override = default;

        // Возвращает число пассажирских мест
        [[nodiscard]] int GetPassengerCapacity() const noexcept
        {
            return m_passengerCapacity;
        }

        // Реализация полиморфного интерфейса BaseVehicle
        [[nodiscard]] std::unique_ptr<BaseVehicle> Clone() const override;
        [[nodiscard]] std::string_view GetKind() const noexcept override;
        [[nodiscard]] Money CalculateServiceCost() const override;
        [[nodiscard]] std::string Describe() const override;
    };

} // namespace rental