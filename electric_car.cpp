#include "electric_car.hpp"

#include "rental_exceptions.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

namespace rental
{

    ElectricCar::ElectricCar(std::string_view model, double mileageKm, Money dailyRate,
        double batteryLevelPercent, double batteryHealthPercent)
        : BaseVehicle{ model, mileageKm, dailyRate }
        , m_batteryLevelPercent{ batteryLevelPercent }
        , m_batteryHealthPercent{ batteryHealthPercent }
    {
        if (m_batteryLevelPercent < MIN_PERCENT || m_batteryLevelPercent > MAX_PERCENT)
        {
            throw InvalidRentalParameterException{ "battery level must be in range [0, 100]" };
        }

        if (m_batteryHealthPercent <= MIN_PERCENT || m_batteryHealthPercent > MAX_PERCENT)
        {
            throw InvalidRentalParameterException{ "battery health must be in range (0, 100]" };
        }
    }

    void ElectricCar::ValidateSpecificRentRules(const Client& /*client*/) const
    {
        // Правило 3: электромобиль нельзя выдать в аренду при заряде ниже 20%
        if (m_batteryLevelPercent < MIN_RENT_BATTERY_PERCENT)
        {
            throw LowBatteryException{ Header(), m_batteryLevelPercent, MIN_RENT_BATTERY_PERCENT };
        }
    }

    void ElectricCar::SetBatteryLevelPercent(double newPercent)
    {
        if (newPercent < MIN_PERCENT || newPercent > MAX_PERCENT)
        {
            throw InvalidRentalParameterException{ "battery level must be in range [0, 100]" };
        }

        m_batteryLevelPercent = newPercent;
    }

    void ElectricCar::ApplyBatteryDegradation(double degradationPercent)
    {
        if (degradationPercent < 0.0)
        {
            throw InvalidRentalParameterException{ "battery degradation must not be negative" };
        }

        m_batteryHealthPercent = std::max(1.0, m_batteryHealthPercent - degradationPercent);
    }

    void ElectricCar::RechargeToFull() noexcept
    {
        m_batteryLevelPercent = MAX_PERCENT;
    }

    bool ElectricCar::IsAvailableForRent() const noexcept
    {
        return BaseVehicle::IsAvailableForRent() && m_batteryLevelPercent >= MIN_RENT_BATTERY_PERCENT;
    }

    std::unique_ptr<BaseVehicle> ElectricCar::Clone() const
    {
        return std::make_unique<ElectricCar>(*this);
    }

    std::string_view ElectricCar::GetKind() const noexcept
    {
        return "ElectricCar";
    }

    Money ElectricCar::CalculateServiceCost() const
    {
        // Чем сильнее деградация аккумулятора, тем дороже обслуживание электромобиля
        const double degradationPercent = MAX_PERCENT - m_batteryHealthPercent;
        const auto batteryServiceKopecks =
            static_cast<std::int64_t>(std::llround(degradationPercent * KOPECKS_PER_DEGRADATION_PCT));
        return Money{ BASE_SERVICE_RUBLES } + Money::FromKopecks(batteryServiceKopecks);
    }

    std::string ElectricCar::Describe() const
    {
        std::ostringstream stream{};
        stream << std::fixed << std::setprecision(1);
        stream << BaseVehicle::Describe()
            << " | battery: " << m_batteryLevelPercent << "%"
            << " | health: " << m_batteryHealthPercent << "%";
        return stream.str();
    }

} // namespace rental