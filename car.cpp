#include "car.hpp"
#include <iostream>

namespace rental
{

    namespace
    {
        constexpr double kBaseCarServiceCost = 1000.0;
        constexpr double kServiceCostPerSeat = 1200.0;
    }

    // Реализация конструктора с параметрами
    Car::Car(std::uint64_t id, std::string_view model, double batteryLevel, double mileage, int passengerCapacity)
        : BaseVehicle(id, model, batteryLevel, mileage)
        , m_passengerCapacity{ passengerCapacity }
    {
        std::cout << "[Car] Constructor called for inventory #" << GetInventoryNumber() << "\n";
    }

    // Конструктор глубокого копирования
    Car::Car(const Car& other)
        : BaseVehicle(other) // Копируем базовую часть
        , m_passengerCapacity{ other.m_passengerCapacity }
    {
        std::cout << "[Car] Deep copy constructor called for inventory #" << GetInventoryNumber() << "\n";
    }

    // Оператор присваивания
    Car& Car::operator=(const Car& other)
    {
        if (this != &other)
        {
            BaseVehicle::operator=(other); // Базовая часть
            m_passengerCapacity = other.m_passengerCapacity;
        }
        return *this;
    }

    // Реализация метода Clone()
    std::unique_ptr<BaseVehicle> Car::Clone() const
    {
        return std::make_unique<Car>(*this); // Вызывает конструктор копирования
    }

    // Реализация метода Describe
    std::string Car::Describe() const
    {
        return BaseVehicle::Describe() + ", seats " + std::to_string(m_passengerCapacity);
    }

    // Деструктор
    Car::~Car()
    {
        std::cout << "[Car] Destructor called for inventory #" << GetInventoryNumber() << "\n";
    }

    // Реализация чисто виртуального метода
    double Car::CalculateServiceCost() const
    {
        // Расчет стоимости техобслуживания для легкового авто
        return kBaseCarServiceCost + (m_passengerCapacity * kServiceCostPerSeat);
    }

    int Car::GetPassengerCapacity() const
    {
        return m_passengerCapacity;
    }

    void Car::RentTo(std::string_view renterName, std::uint32_t renterExperienceYears)
    {
        m_isRented = true;
        std::cout << "[Car] Rented #" << GetInventoryNumber()
            << " to " << renterName
            << " (experience: " << renterExperienceYears << " yrs)\n";
    }

    void Car::ReturnFromRent()
    {
        m_isRented = false;
        std::cout << "[Car] Returned #" << GetInventoryNumber() << "\n";
    }

    bool Car::IsAvailableForRent() const
    {
        return !m_isRented && GetBatteryLevel() >= 20.0;
    }

}  // namespace rental