#pragma once
#include "BaseVehicle.hpp"
#include "IRentable.hpp"
#include <cstdint>
#include <memory>
#include <string_view>

namespace rental
{
	class Truck : public BaseVehicle, public IRentable
	{
	private:
		double m_loadCapacityTons{ 5.0 }; // Поле только только для грузовика
		bool m_isRented{ false };         // Состояние аренды для контракта IRentable

	public:
		// Конструктор с параметрами
		Truck(std::uint64_t id, std::string_view model, double batteryLevel, double mileage, double loadCapacityTons);

		// Деструктор (будет выводить сообщение для отслеживания порядка уничтожения)
		~Truck() override;

		// Конструкторы перемещения/копирования
		Truck(const Truck& other);
		Truck& operator=(const Truck& other);

		Truck(Truck&&) = default;
		Truck& operator=(Truck&&) = default;

		[[nodiscard]] std::unique_ptr<BaseVehicle> Clone() const override;

		// Обязательная реализация чисто виртуального метода из BaseVehicle
		[[nodiscard]] double CalculateServiceCost() const;

		// Виртуальный метод Describe() с запретом дальнейшего наследования
		[[nodiscard]] std::string Describe() const override final;

		[[nodiscard]] double GetLoadCapacityTons() const;

		// Реализация интерфейса IRentable
		void RentTo(std::string_view renterName, std::uint32_t renterExperienceYears) override;
		void ReturnFromRent() override;
		[[nodiscard]] bool IsAvailableForRent() const override;
	};
}  // namespace rental