#include "base_vehicle.hpp"

#include "rental_exceptions.hpp"

#include <iomanip>
#include <sstream>

namespace rental
{

    std::string_view VehicleStatusToString(VehicleStatus status) noexcept
    {
        switch (status)
        {
        case VehicleStatus::eAvailable:
            return "Available";
        case VehicleStatus::eRented:
            return "Rented";
        case VehicleStatus::eUnderInspection:
            return "Under Inspection";
        case VehicleStatus::eInMaintenance:
            return "In Maintenance";
        }

        return "Unknown";
    }

    BaseVehicle::BaseVehicle(std::string_view model, double mileageKm, Money dailyRate)
        : m_inventoryNumber{ NextInventoryNumber() }
        , m_model{ model }
        , m_mileageKm{ mileageKm }
        , m_lastMaintenanceMileageKm{ mileageKm }
        , m_dailyRate{ dailyRate }
    {
        if (m_model.empty())
        {
            throw InvalidRentalParameterException{ "vehicle model must not be empty" };
        }

        if (m_mileageKm < 0.0)
        {
            throw InvalidRentalParameterException{ "vehicle mileage must not be negative" };
        }

        if (m_dailyRate.IsNegative() || m_dailyRate.IsZero())
        {
            throw InvalidRentalParameterException{ "daily rental rate must be positive" };
        }

        ++s_totalCreatedVehicles;
    }

    BaseVehicle::BaseVehicle(const BaseVehicle& other)
        : m_inventoryNumber{ NextInventoryNumber() } // Клон получает собственный инвентарный номер
        , m_model{ other.m_model }
        , m_mileageKm{ other.m_mileageKm }
        , m_lastMaintenanceMileageKm{ other.m_lastMaintenanceMileageKm }
        , m_dailyRate{ other.m_dailyRate }
        , m_status{ other.m_status }
        , m_maintenanceHistory{ other.m_maintenanceHistory } // Глубокое копирование вектора записей ТО
    {
        ++s_totalCreatedVehicles;
    }

    BaseVehicle& BaseVehicle::operator=(const BaseVehicle& other)
    {
        if (this != &other)
        {
            // Собственный инвентарный номер сохраняется за текущим объектом
            m_model = other.m_model;
            m_mileageKm = other.m_mileageKm;
            m_lastMaintenanceMileageKm = other.m_lastMaintenanceMileageKm;
            m_dailyRate = other.m_dailyRate;
            m_status = other.m_status;
            m_maintenanceHistory = other.m_maintenanceHistory;
        }

        return *this;
    }

    int BaseVehicle::NextInventoryNumber() noexcept
    {
        return ++s_lastInventoryNumber;
    }

    std::size_t BaseVehicle::GetTotalCreatedVehicles() noexcept
    {
        return s_totalCreatedVehicles;
    }

    std::string BaseVehicle::Header() const
    {
        return "[" + std::string{ GetKind() } + " #" + std::to_string(m_inventoryNumber) + "] " + m_model;
    }

    void BaseVehicle::ValidateSpecificRentRules(const Client& /*client*/) const
    {
        // По умолчанию дополнительных ограничений нет; наследники переопределяют при необходимости
    }

    std::string BaseVehicle::Describe() const
    {
        std::ostringstream stream{};
        stream << std::fixed << std::setprecision(1);
        stream << Header()
            << " | status: " << VehicleStatusToString(m_status)
            << " | rate: " << m_dailyRate.ToString() << "/day"
            << " | mileage: " << m_mileageKm << " km"
            << " (since service: " << GetMileageSinceLastMaintenanceKm() << " km)";
        return stream.str();
    }

    void BaseVehicle::ValidateForRent(const Client& client) const
    {
        // Правило 2: договор аренды нельзя оформить для ТС в статусах Rented, Under Inspection или In Maintenance
        if (m_status != VehicleStatus::eAvailable)
        {
            throw VehicleUnavailableException{
                Header(),
                "current status is " + std::string{ VehicleStatusToString(m_status) } };
        }

        // Правило 4: ТС с превышенным межсервисным пробегом не допускается к выдаче
        if (NeedsMaintenance())
        {
            throw VehicleUnavailableException{
                Header(),
                "maintenance interval (10000 km) exceeded" };
        }

        // Базовая проверка безопасности: арендатор должен быть совершеннолетним
        if (client.GetAge() < MIN_RENTER_AGE)
        {
            throw RentalDomainException{
                "Client \"" + std::string{ client.GetFullName() }
                + "\" is under minimum rental age (" + std::to_string(MIN_RENTER_AGE) + ")" };
        }

        // Шаг шаблонного метода для специфических правил конкретного типа ТС
        ValidateSpecificRentRules(client);
    }

    void BaseVehicle::RentTo(const Client& client)
    {
        // Сначала выполняем все проверки (строгая гарантия безопасности исключений)
        ValidateForRent(client);
        m_status = VehicleStatus::eRented;
    }

    void BaseVehicle::BeginReturnInspection()
    {
        if (m_status != VehicleStatus::eRented)
        {
            throw RentalDomainException{
                Header() + " cannot begin return inspection because its status is "
                + std::string{ VehicleStatusToString(m_status) } };
        }

        m_status = VehicleStatus::eUnderInspection;
    }

    bool BaseVehicle::IsAvailableForRent() const noexcept
    {
        return m_status == VehicleStatus::eAvailable && !NeedsMaintenance();
    }

    bool BaseVehicle::CompleteReturnInspection(double addedMileageKm, std::uint64_t maintenanceRecordId,
        std::string_view inspectionDate)
    {
        if (m_status != VehicleStatus::eUnderInspection)
        {
            throw RentalDomainException{
                Header() + " is not under inspection (current status: "
                + std::string{ VehicleStatusToString(m_status) } + ")" };
        }

        if (addedMileageKm < 0.0)
        {
            throw InvalidRentalParameterException{ "added mileage must not be negative" };
        }

        m_mileageKm += addedMileageKm;

        // Правило 4: при превышении межсервисного интервала 10 000 км ТС обязано перейти на ТО
        if (NeedsMaintenance())
        {
            m_status = VehicleStatus::eInMaintenance;
            m_maintenanceHistory.emplace_back(
                maintenanceRecordId,
                "Scheduled maintenance after exceeding 10000 km service interval",
                CalculateServiceCost(),
                inspectionDate);
            return true;
        }

        m_status = VehicleStatus::eAvailable;
        return false;
    }

    void BaseVehicle::SendToMaintenance(std::uint64_t recordId, std::string_view workDescription,
        Money cost, std::string_view date)
    {
        if (m_status == VehicleStatus::eRented)
        {
            throw RentalDomainException{
                Header() + " cannot be sent to maintenance while rented" };
        }

        // Сначала формируем запись (проверка параметров до изменения состояния — строгая гарантия)
        MaintenanceRecord record{ recordId, workDescription, cost, date };
        m_maintenanceHistory.push_back(std::move(record));
        m_status = VehicleStatus::eInMaintenance;
    }

    void BaseVehicle::CompleteMaintenance()
    {
        if (m_status != VehicleStatus::eInMaintenance)
        {
            throw RentalDomainException{
                Header() + " is not in maintenance (current status: "
                + std::string{ VehicleStatusToString(m_status) } + ")" };
        }

        // Фиксируем новый базовый пробег после выполнения обслуживания и открываем ТС для аренды
        m_lastMaintenanceMileageKm = m_mileageKm;
        m_status = VehicleStatus::eAvailable;
    }

    bool BaseVehicle::NeedsMaintenance() const noexcept
    {
        return GetMileageSinceLastMaintenanceKm() > MAINTENANCE_INTERVAL_KM;
    }

    std::ostream& operator<<(std::ostream& out, const BaseVehicle& vehicle)
    {
        return out << vehicle.Describe();
    }

} // namespace rental