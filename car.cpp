#include "car.hpp"

#include "rental_exceptions.hpp"

namespace rental
{

    Car::Car(std::string_view model, double mileageKm, Money dailyRate, int passengerCapacity)
        : BaseVehicle{ model, mileageKm, dailyRate }
        , m_passengerCapacity{ passengerCapacity }
    {
        if (m_passengerCapacity <= 0)
        {
            throw InvalidRentalParameterException{ "car passenger capacity must be positive" };
        }
    }

    std::unique_ptr<BaseVehicle> Car::Clone() const
    {
        return std::make_unique<Car>(*this);
    }

    std::string_view Car::GetKind() const noexcept
    {
        return "Car";
    }

    Money Car::CalculateServiceCost() const
    {
        return Money{ BASE_SERVICE_RUBLES } + (Money{ RUBLES_PER_SEAT } * m_passengerCapacity);
    }

    std::string Car::Describe() const
    {
        return BaseVehicle::Describe() + " | seats: " + std::to_string(m_passengerCapacity);
    }

} // namespace rental