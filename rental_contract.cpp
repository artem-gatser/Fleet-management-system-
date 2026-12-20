#include "rental_contract.hpp"

#include "rental_exceptions.hpp"

#include <utility>

namespace rental
{

    std::string_view ContractStateToString(ContractState state) noexcept
    {
        switch (state)
        {
        case ContractState::eActive:
            return "Active";
        case ContractState::eCompleted:
            return "Completed";
        }

        return "Unknown";
    }

    RentalContract::RentalContract(std::uint64_t contractId, const std::shared_ptr<Client>& client,
        const std::shared_ptr<BaseVehicle>& vehicle, std::uint32_t plannedDays,
        std::unique_ptr<IRentalPricingPolicy> pricingPolicy)
        : m_contractId{ contractId }
        , m_client{ client }
        , m_vehicle{ vehicle }
        , m_plannedDays{ plannedDays }
        , m_pricingPolicy{ std::move(pricingPolicy) }
    {
        if (!client)
        {
            throw InvalidRentalParameterException{ "contract client must not be null" };
        }

        if (!vehicle)
        {
            throw InvalidRentalParameterException{ "contract vehicle must not be null" };
        }

        if (m_plannedDays == 0)
        {
            throw InvalidRentalParameterException{ "planned rental days must be greater than zero" };
        }

        if (!m_pricingPolicy)
        {
            throw InvalidRentalParameterException{ "pricing policy must not be null" };
        }

        // Сохраняем снимки ключевых данных для отчётности и истории
        m_clientId = client->GetId();
        m_clientNameSnapshot = std::string{ client->GetFullName() };
        m_vehicleInventoryNumber = vehicle->GetInventoryNumber();
        m_vehicleModelSnapshot = std::string{ vehicle->GetModel() };
        m_dailyRate = vehicle->GetDailyRate();

        RecalculatePlannedCost();
    }

    void RentalContract::EnsureActive() const
    {
        // Правило 6: закрытый договор не подлежит никаким изменениям
        if (m_state == ContractState::eCompleted)
        {
            throw ContractImmutableException{ m_contractId };
        }
    }

    void RentalContract::RecalculatePlannedCost()
    {
        m_baseCost = m_pricingPolicy->CalculateBaseCost(m_dailyRate, m_plannedDays);
        m_penaltyCost = Money{};
        m_totalCost = m_baseCost;
    }

    void RentalContract::SetPricingPolicy(std::unique_ptr<IRentalPricingPolicy> newPolicy)
    {
        EnsureActive();

        if (!newPolicy)
        {
            throw InvalidRentalParameterException{ "new pricing policy must not be null" };
        }

        m_pricingPolicy = std::move(newPolicy);
        RecalculatePlannedCost();
    }

    void RentalContract::UpdatePlannedDays(std::uint32_t newPlannedDays)
    {
        EnsureActive();

        if (newPlannedDays == 0)
        {
            throw InvalidRentalParameterException{ "planned rental days must be greater than zero" };
        }

        m_plannedDays = newPlannedDays;
        RecalculatePlannedCost();
    }

    void RentalContract::ReassignClient(const std::shared_ptr<Client>& newClient)
    {
        EnsureActive();

        if (!newClient)
        {
            throw InvalidRentalParameterException{ "new client must not be null" };
        }

        m_client = newClient;
        m_clientId = newClient->GetId();
        m_clientNameSnapshot = std::string{ newClient->GetFullName() };
    }

    void RentalContract::ReassignVehicle(const std::shared_ptr<BaseVehicle>& newVehicle)
    {
        EnsureActive();

        if (!newVehicle)
        {
            throw InvalidRentalParameterException{ "new vehicle must not be null" };
        }

        m_vehicle = newVehicle;
        m_vehicleInventoryNumber = newVehicle->GetInventoryNumber();
        m_vehicleModelSnapshot = std::string{ newVehicle->GetModel() };
        m_dailyRate = newVehicle->GetDailyRate();
        RecalculatePlannedCost();
    }

    Money RentalContract::Complete(std::uint32_t actualDays)
    {
        EnsureActive();

        if (actualDays == 0)
        {
            throw InvalidRentalParameterException{ "actual rental days must be greater than zero" };
        }

        m_actualDays = actualDays;

        // Правило 5: если фактический срок больше планового, начисляется штраф за каждый день просрочки
        m_overdueDays = (m_actualDays > m_plannedDays) ? (m_actualDays - m_plannedDays) : 0;
        m_penaltyCost = m_pricingPolicy->CalculateLatePenalty(m_dailyRate, m_overdueDays);
        m_totalCost = m_baseCost + m_penaltyCost;
        m_state = ContractState::eCompleted;

        return m_totalCost;
    }

    std::string RentalContract::GetPricingPolicyName() const
    {
        return m_pricingPolicy->GetName();
    }

    std::string RentalContract::Describe() const
    {
        std::string result = "Contract #" + std::to_string(m_contractId)
            + " [" + std::string{ ContractStateToString(m_state) } + "]"
            + " | client: " + m_clientNameSnapshot + " (#" + std::to_string(m_clientId) + ")"
            + " | vehicle: #" + std::to_string(m_vehicleInventoryNumber) + " " + m_vehicleModelSnapshot
            + " | planned: " + std::to_string(m_plannedDays) + " d";

        if (m_state == ContractState::eCompleted)
        {
            result += " | actual: " + std::to_string(m_actualDays) + " d"
                + " | overdue: " + std::to_string(m_overdueDays) + " d"
                + " | penalty: " + m_penaltyCost.ToString();
        }

        result += " | total: " + m_totalCost.ToString()
            + " | policy: " + GetPricingPolicyName();
        return result;
    }

    std::ostream& operator<<(std::ostream& out, const RentalContract& contract)
    {
        return out << contract.Describe();
    }

} // namespace rental