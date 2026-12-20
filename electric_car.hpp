#pragma once

#include "base_vehicle.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace rental
{

    // Электромобиль — ТС с электрическим двигателем, контролем уровня заряда и деградации батареи.
    // Правило 3: не может быть переведён в статус Rented при уровне заряда ниже 20%.
    class ElectricCar final : public BaseVehicle
    {
    private:
        static constexpr double MIN_RENT_BATTERY_PERCENT = 20.0;  // Минимальный заряд для выдачи (%)
        static constexpr double MIN_PERCENT = 0.0;   // Нижняя граница процента
        static constexpr double MAX_PERCENT = 100.0; // Верхняя граница процента
        static constexpr std::int64_t BASE_SERVICE_RUBLES = 4000;  // Базовая стоимость ТО электромобиля
        static constexpr double KOPECKS_PER_DEGRADATION_PCT = 15000.0; // 150 руб. за каждый % деградации

        double m_batteryLevelPercent{ 100.0 };  // Текущий уровень заряда батареи (0..100%)
        double m_batteryHealthPercent{ 100.0 }; // Состояние здоровья батареи с учётом деградации (0..100%)

    protected:
        // Переопределённый шаг шаблонного метода: проверка правила минимального заряда (>= 20%)
        void ValidateSpecificRentRules(const Client& client) const override;

    public:
        // Конструктор с валидацией заряда и состояния аккумулятора
        ElectricCar(std::string_view model, double mileageKm, Money dailyRate,
            double batteryLevelPercent, double batteryHealthPercent = 100.0);

        ElectricCar() = delete;
        ElectricCar(const ElectricCar&) = default;
        ElectricCar(ElectricCar&&) noexcept = default;
        ElectricCar& operator=(const ElectricCar&) = default;
        ElectricCar& operator=(ElectricCar&&) noexcept = default;
        ~ElectricCar() override = default;

        // Возвращает минимально допустимый заряд для выдачи в аренду
        [[nodiscard]] static constexpr double GetMinRentBatteryPercent() noexcept
        {
            return MIN_RENT_BATTERY_PERCENT;
        }

        // Геттеры параметров батареи
        [[nodiscard]] double GetBatteryLevelPercent() const noexcept
        {
            return m_batteryLevelPercent;
        }

        [[nodiscard]] double GetBatteryHealthPercent() const noexcept
        {
            return m_batteryHealthPercent;
        }

        // Изменяет текущий уровень заряда батареи с проверкой диапазона [0..100]
        void SetBatteryLevelPercent(double newPercent);

        // Фиксирует деградацию аккумулятора (снижает процент здоровья батареи)
        void ApplyBatteryDegradation(double degradationPercent);

        // Полностью заряжает батарею до 100%
        void RechargeToFull() noexcept;

        // Учитывает дополнительное ограничение: при заряде < 20% электромобиль недоступен
        [[nodiscard]] bool IsAvailableForRent() const noexcept override;

        // Реализация полиморфного интерфейса BaseVehicle
        [[nodiscard]] std::unique_ptr<BaseVehicle> Clone() const override;
        [[nodiscard]] std::string_view GetKind() const noexcept override;
        [[nodiscard]] Money CalculateServiceCost() const override;
        [[nodiscard]] std::string Describe() const override;
    };

} // namespace rental