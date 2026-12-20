#include "maintenance_record.hpp"

#include "rental_exceptions.hpp"

namespace rental
{

    MaintenanceRecord::MaintenanceRecord(std::uint64_t id, std::string_view workDescription, Money cost,
        std::string_view date)
        : m_id{ id }
        , m_workDescription{ workDescription }
        , m_cost{ cost }
        , m_date{ date }
    {
        // Проверяем корректность описания, стоимости и даты перед завершением создания объекта
        if (m_workDescription.empty())
        {
            throw InvalidRentalParameterException{ "maintenance work description must not be empty" };
        }

        if (m_cost.IsNegative())
        {
            throw InvalidRentalParameterException{ "maintenance cost must not be negative" };
        }

        if (m_date.empty())
        {
            throw InvalidRentalParameterException{ "maintenance date must not be empty" };
        }
    }

    std::string MaintenanceRecord::Describe() const
    {
        return "Maintenance #" + std::to_string(m_id) + " [" + m_date + "]: " + m_workDescription
            + " - " + m_cost.ToString();
    }

    std::ostream& operator<<(std::ostream& out, const MaintenanceRecord& record)
    {
        return out << record.Describe();
    }

} // namespace rental