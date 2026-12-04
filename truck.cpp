#include "truck.hpp"
#include <iostream>
#include <memory>

namespace rental
{

	namespace
	{
		constexpr double kBaseTruckServiceCost = 5000.0;
		constexpr double kServiceCostPerTon = 1200.0;
	}

	// Конструктор грузового автомобиля с параметрами
	Truck::Truck(std::uint64_t id, std::string_view model, double batteryLevel, double mileage, double loadCapacityTons)
		: BaseVehicle(id, model, batteryLevel, mileage)
		, m_loadCapacityTons{ loadCapacityTons }
	{
		std::cout << "[Truck] Constructor called for inventory #" << GetInventoryNumber() << "\n";
	}

	// Конструктор глубокого копирования (история ТО уже глубоко копируется в BaseVehicle)
	Truck::Truck(const Truck& other)
		: BaseVehicle(other)
		, m_loadCapacityTons{ other.m_loadCapacityTons }
	{
		std::cout << "[Truck] Deep copy constructor called for inventory #" << GetInventoryNumber() << "\n";
	}

	// Оператор копирующего присваивания (история ТО обновляется в BaseVehicle::operator=)
	Truck& Truck::operator=(const Truck& other)
	{
		if (this != &other)
		{
			BaseVehicle::operator=(other);
			m_loadCapacityTons = other.m_loadCapacityTons;
		}
		return *this;
	}

	// Деструктор грузового автомобиля
	Truck::~Truck()
	{
		std::cout << "[Truck] Destructor called for inventory #" << GetInventoryNumber() << "\n";
	}

	// Полиморфное описание грузового автомобиля
	std::string Truck::Describe() const
	{
		return "[TRUCK #" + std::to_string(GetInventoryNumber()) + "] Model: " +
			std::string(GetModel()) + ", payload: " + std::to_string(m_loadCapacityTons) + " t";
	}

	// Полиморфное клонирование объекта через конструктор копирования
	std::unique_ptr<BaseVehicle> Truck::Clone() const
	{
		return std::make_unique<Truck>(*this);
	}

	// Расчет стоимости техобслуживания грузовика в зависимости от грузоподъемности
	double Truck::CalculateServiceCost() const
	{
		return kBaseTruckServiceCost + (m_loadCapacityTons * kServiceCostPerTon);
	}

	// Геттер грузоподъемности в тоннах
	double Truck::GetLoadCapacityTons() const
	{
		return m_loadCapacityTons;
	}

	void Truck::RentTo(std::string_view renterName, std::uint32_t renterExperienceYears)
	{
		m_isRented = true;
		std::cout << "[Truck] Rented #" << GetInventoryNumber()
			<< " to " << renterName
			<< " (experience: " << renterExperienceYears << " yrs, payload: "
			<< m_loadCapacityTons << " t)\n";
	}

	void Truck::ReturnFromRent()
	{
		m_isRented = false;
		std::cout << "[Truck] Returned #" << GetInventoryNumber() << "\n";
	}

	bool Truck::IsAvailableForRent() const
	{
		return !m_isRented && GetBatteryLevel() >= 20.0;
	}
}  // namespace rental