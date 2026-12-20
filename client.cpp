#include "client.hpp"

#include "rental_exceptions.hpp"

namespace rental
{

    Client::Client(std::uint64_t id, std::string_view fullName, std::uint32_t age,
        std::uint32_t driverExperienceYears)
        : m_id{ id }
        , m_fullName{ fullName }
        , m_age{ age }
        , m_driverExperienceYears{ driverExperienceYears }
    {
        // Проверяем базовые инварианты сущности клиента
        if (m_fullName.empty())
        {
            throw InvalidRentalParameterException{ "client full name must not be empty" };
        }

        if (m_age == 0)
        {
            throw InvalidRentalParameterException{ "client age must be greater than zero" };
        }

        if (m_driverExperienceYears > m_age)
        {
            throw InvalidRentalParameterException{ "driver experience cannot exceed client age" };
        }
    }

    void Client::UpdateDriverExperience(std::uint32_t newExperienceYears)
    {
        if (newExperienceYears > m_age)
        {
            throw InvalidRentalParameterException{ "driver experience cannot exceed client age" };
        }

        m_driverExperienceYears = newExperienceYears;
    }

    std::string Client::Describe() const
    {
        return "Client #" + std::to_string(m_id) + ": " + m_fullName
            + " (age: " + std::to_string(m_age)
            + ", experience: " + std::to_string(m_driverExperienceYears) + " yrs)";
    }

    std::ostream& operator<<(std::ostream& out, const Client& client)
    {
        return out << client.Describe();
    }

} // namespace rental