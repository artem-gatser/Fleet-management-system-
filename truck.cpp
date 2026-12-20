#include "truck.hpp"

#include "rental_exceptions.hpp"

#include <cmath>
#include <iomanip>
#include <sstream>

namespace rental
{

    Truck::Truck(std::string_view model, double mileageKm, Money dailyRate, double loadCapacityTons)
        : BaseVehicle{ model, mileageKm, dailyRate }
        , m_loadCapacityTons{ loadCapacityTons }
    {
        if (m_loadCapacityTons <= 0.0)
        {
            throw InvalidRentalParameterException{ "truck load capacity must be positive" };
        }
    }

    void Truck::ValidateSpecificRentRules(const Client& client) const
    {
        // Правило 1: грузовой автомобиль не может быть выдан клиенту со стажем менее 3 лет
        if (client.GetDriverExperienceYears() < MIN_DRIVER_EXPERIENCE_YEARS)
        {
            throw InsufficientExperienceException{
                client.GetFullName(),
                client.GetDriverExperienceYears(),
                MIN_DRIVER_EXPERIENCE_YEARS };
        }
    }

    std::unique_ptr<BaseVehicle> Truck::Clone() const
    {
        return std::make_unique<Truck>(*this);
    }

    std::string_view Truck::GetKind() const noexcept
    {
        return "Truck";
    }

    Money Truck::CalculateServiceCost() const
    {
        const auto tonnageKopecks = static_cast<std::int64_t>(std::llround(m_loadCapacityTons * KOPECKS_PER_TON));
        return Money{ BASE_SERVICE_RUBLES } + Money::FromKopecks(tonnageKopecks);
    }

    std::string Truck::Describe() const
    {
        std::ostringstream stream{};
        stream << std::fixed << std::setprecision(1);
        stream << BaseVehicle::Describe() << " | payload: " << m_loadCapacityTons << " t";
        return stream.str();
    }

} // namespace rental