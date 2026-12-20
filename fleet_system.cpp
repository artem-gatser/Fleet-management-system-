#include "fleet_system.hpp"

#include "rental_exceptions.hpp"

#include <algorithm>
#include <ranges>
#include <utility>

namespace rental
{

    namespace
    {

        // Вспомогательный шаблон для объединения нескольких лямбд в std::visit (ЛР 7)
        template <typename... Handlers>
        struct Overloaded : Handlers...
        {
            using Handlers::operator()...;
        };

        constexpr std::uint32_t DISCOUNT_POLICY_PERCENT = 20;
        constexpr std::uint32_t LONG_TERM_MIN_DAYS = 5;
        constexpr std::uint32_t LONG_TERM_PAY_PERCENT = 85; // Скидка 15% при аренде от 5 суток
        constexpr std::int64_t LONG_TERM_FIXED_FINE_RUB = 2000;
        constexpr double BATTERY_DEGRADATION_PER_1000_KM = 0.2; // 0.2% деградации батареи на каждые 1000 км

    } // namespace

    std::string_view PricingPolicyKindToString(PricingPolicyKind kind) noexcept
    {
        switch (kind)
        {
        case PricingPolicyKind::eStandard:
            return "Standard";
        case PricingPolicyKind::eDiscount:
            return "Discount (-20%)";
        case PricingPolicyKind::eLongTerm:
            return "Long-Term (lambda policy)";
        }

        return "Unknown";
    }

    std::unique_ptr<IRentalPricingPolicy> FleetSystem::CreatePricingPolicy(PricingPolicyKind kind)
    {
        switch (kind)
        {
        case PricingPolicyKind::eStandard:
            return std::make_unique<StandardPricingPolicy>();

        case PricingPolicyKind::eDiscount:
            return std::make_unique<DiscountPricingPolicy>(DISCOUNT_POLICY_PERCENT);

        case PricingPolicyKind::eLongTerm:
            // Конфигурирование поведения через лямбды и std::function (ЛР 7)
            return std::make_unique<CustomPricingPolicy>(
                "Long-Term (-15% for 5+ days, 2000 rub./day penalty)",
                [](Money dailyRate, std::uint32_t plannedDays) {
                    const Money raw = dailyRate * static_cast<std::int64_t>(plannedDays);
                    if (plannedDays >= LONG_TERM_MIN_DAYS)
                    {
                        return raw.ScaleByPercent(LONG_TERM_PAY_PERCENT);
                    }
                    return raw;
                },
                [](Money /*dailyRate*/, std::uint32_t overdueDays) {
                    return Money{ LONG_TERM_FIXED_FINE_RUB } * static_cast<std::int64_t>(overdueDays);
                });
        }

        throw InvalidRentalParameterException{ "unknown pricing policy kind" };
    }

    RentalContract* FleetSystem::FindContractMutable(std::uint64_t contractId) noexcept
    {
        const auto it = std::ranges::find_if(m_contracts, [contractId](const RentalContract& contract) {
            return contract.GetId() == contractId;
            });

        return (it != m_contracts.end()) ? &(*it) : nullptr;
    }

    void FleetSystem::SeedDemoData()
    {
        // Демонстрация шаблонного метода TakeAllFrom из RentalCatalog<T> (ЛР 6):
        // сначала наполняем специализированный каталог легковых авто, затем переносим в общий автопарк.
        RentalCatalog<Car> incomingCars{ "Incoming Cars" };
        incomingCars.Add(std::make_shared<Car>("Toyota Camry", 18500.0, DEFAULT_DAILY_RATES[0], 5));
        incomingCars.Add(std::make_shared<Car>("Skoda Octavia", 42000.0, Money{ 2900 }, 5));
        m_fleet.TakeAllFrom(incomingCars);

        // Грузовые автомобили
        (void)RegisterTruck("Volvo FH16", 65000.0, DEFAULT_DAILY_RATES[1], 18.5);
        (void)RegisterTruck("GAZelle Next", 31200.0, Money{ 4200 }, 3.5);

        // Электромобили (один с нормальным зарядом, один разряжен ниже 20% для демонстрации правила 3)
        (void)RegisterElectricCar("Hyundai Ioniq 5", 9400.0, DEFAULT_DAILY_RATES[2], 82.0, 96.5);
        (void)RegisterElectricCar("Tesla Model 3", 21500.0, Money{ 5200 }, 15.0, 94.0);

        // Стартовый реестр клиентов (разный возраст и водительский стаж)
        (void)RegisterClient("Ivan Petrov", 31, 7);
        (void)RegisterClient("Alexey Smirnov", 20, 1);
        (void)RegisterClient("Elena Sokolova", 28, 5);
    }

    int FleetSystem::RegisterCar(std::string_view model, double mileageKm, Money dailyRate,
        int passengerCapacity)
    {
        auto car = std::make_shared<Car>(model, mileageKm, dailyRate, passengerCapacity);
        const int inventoryNumber = car->GetInventoryNumber();
        m_fleet.Add(std::move(car));
        return inventoryNumber;
    }

    int FleetSystem::RegisterTruck(std::string_view model, double mileageKm, Money dailyRate,
        double loadCapacityTons)
    {
        auto truck = std::make_shared<Truck>(model, mileageKm, dailyRate, loadCapacityTons);
        const int inventoryNumber = truck->GetInventoryNumber();
        m_fleet.Add(std::move(truck));
        return inventoryNumber;
    }

    int FleetSystem::RegisterElectricCar(std::string_view model, double mileageKm, Money dailyRate,
        double batteryLevelPercent, double batteryHealthPercent)
    {
        auto ev = std::make_shared<ElectricCar>(model, mileageKm, dailyRate, batteryLevelPercent,
            batteryHealthPercent);
        const int inventoryNumber = ev->GetInventoryNumber();
        m_fleet.Add(std::move(ev));
        return inventoryNumber;
    }

    int FleetSystem::CloneVehicleToFleet(int sourceInventoryNumber)
    {
        const auto source = FindVehicleByNumber(sourceInventoryNumber);
        if (!source)
        {
            throw EntityNotFoundException{ "vehicle #" + std::to_string(sourceInventoryNumber) };
        }

        // Паттерн «Прототип»: полиморфное глубокое копирование с новым инвентарным номером
        std::unique_ptr<BaseVehicle> clonedUnique = source->Clone();
        std::shared_ptr<BaseVehicle> clonedShared{ std::move(clonedUnique) };
        const int newInventoryNumber = clonedShared->GetInventoryNumber();
        m_fleet.Add(std::move(clonedShared));
        return newInventoryNumber;
    }

    std::uint64_t FleetSystem::RegisterClient(std::string_view fullName, std::uint32_t age,
        std::uint32_t driverExperienceYears)
    {
        const std::uint64_t newId = m_nextClientId;
        auto client = std::make_shared<Client>(newId, fullName, age, driverExperienceYears);
        m_clients.push_back(std::move(client));
        ++m_nextClientId;
        return newId;
    }

    std::uint64_t FleetSystem::CreateRental(std::uint64_t clientId, int vehicleInventoryNumber,
        std::uint32_t plannedDays, PricingPolicyKind policyKind)
    {
        const auto client = FindClientById(clientId);
        if (!client)
        {
            throw EntityNotFoundException{ "client #" + std::to_string(clientId) };
        }

        const auto vehicle = FindVehicleByNumber(vehicleInventoryNumber);
        if (!vehicle)
        {
            throw EntityNotFoundException{ "vehicle #" + std::to_string(vehicleInventoryNumber) };
        }

        // Создаём объект договора до изменения статуса ТС (проверка plannedDays и политики)
        const std::uint64_t contractId = m_nextContractId;
        RentalContract contract{ contractId, client, vehicle, plannedDays, CreatePricingPolicy(policyKind) };

        // Переводим ТС в статус Rented; при нарушении правил 1–4 выбрасывается исключение,
        // и договор не попадает в реестр (строгая гарантия безопасности исключений).
        vehicle->RentTo(*client);

        m_contracts.push_back(std::move(contract));
        ++m_nextContractId;
        return contractId;
    }

    ReturnOutcome FleetSystem::ReturnVehicle(std::uint64_t contractId, std::uint32_t actualDays,
        double addedMileageKm, std::string_view inspectionDate,
        std::optional<double> updatedBatteryPercent)
    {
        RentalContract* contract = FindContractMutable(contractId);
        if (!contract)
        {
            throw EntityNotFoundException{ "contract #" + std::to_string(contractId) };
        }

        if (!contract->IsActive())
        {
            throw ContractImmutableException{ contractId };
        }

        if (actualDays == 0)
        {
            throw InvalidRentalParameterException{ "actual rental days must be greater than zero" };
        }

        if (addedMileageKm < 0.0)
        {
            throw InvalidRentalParameterException{ "added mileage must not be negative" };
        }

        if (inspectionDate.empty())
        {
            throw InvalidRentalParameterException{ "inspection date must not be empty" };
        }

        const auto vehicle = contract->LockVehicle();
        if (!vehicle)
        {
            throw EntityNotFoundException{ "vehicle referenced by contract #" + std::to_string(contractId) };
        }

        // Проверяем уровень заряда заранее, если он указан для электромобиля
        auto* electricCar = dynamic_cast<ElectricCar*>(vehicle.get());
        if (electricCar && updatedBatteryPercent.has_value())
        {
            if (*updatedBatteryPercent < 0.0 || *updatedBatteryPercent > 100.0)
            {
                throw InvalidRentalParameterException{ "battery level must be in range [0, 100]" };
            }
        }

        // Шаг 1: перевод ТС из статуса Rented в статус Under Inspection
        vehicle->BeginReturnInspection();

        // Шаг 2: если это электромобиль, обновляем заряд и учитываем деградацию батареи по пробегу
        if (electricCar)
        {
            if (updatedBatteryPercent.has_value())
            {
                electricCar->SetBatteryLevelPercent(*updatedBatteryPercent);
            }

            if (addedMileageKm > 0.0)
            {
                const double degradation = (addedMileageKm / 1000.0) * BATTERY_DEGRADATION_PER_1000_KM;
                electricCar->ApplyBatteryDegradation(degradation);
            }
        }

        // Шаг 3: завершаем приёмочный осмотр; при превышении 10 000 км ТС переходит в In Maintenance
        const std::uint64_t candidateMaintenanceId = m_nextMaintenanceRecordId;
        const bool sentToMaintenance =
            vehicle->CompleteReturnInspection(addedMileageKm, candidateMaintenanceId, inspectionDate);

        if (sentToMaintenance)
        {
            ++m_nextMaintenanceRecordId;
        }

        // Шаг 4: закрываем договор и рассчитываем итоговую стоимость с учётом штрафа (правила 5 и 6)
        const Money totalCost = contract->Complete(actualDays);

        if (sentToMaintenance)
        {
            return SentToMaintenanceOutcome{
                contract->GetId(),
                vehicle->GetInventoryNumber(),
                contract->GetOverdueDays(),
                contract->GetPenaltyCost(),
                totalCost,
                candidateMaintenanceId,
                vehicle->CalculateServiceCost() };
        }

        return ReturnedAvailableOutcome{
            contract->GetId(),
            vehicle->GetInventoryNumber(),
            contract->GetOverdueDays(),
            contract->GetPenaltyCost(),
            totalCost };
    }

    void FleetSystem::ChangeContractPricingPolicy(std::uint64_t contractId, PricingPolicyKind newPolicyKind)
    {
        RentalContract* contract = FindContractMutable(contractId);
        if (!contract)
        {
            throw EntityNotFoundException{ "contract #" + std::to_string(contractId) };
        }

        // Правило 6: если договор уже завершён, внутри SetPricingPolicy будет выброшено исключение
        contract->SetPricingPolicy(CreatePricingPolicy(newPolicyKind));
    }

    std::uint64_t FleetSystem::SendVehicleToMaintenance(int inventoryNumber, std::string_view workDescription,
        Money cost, std::string_view date)
    {
        const auto vehicle = FindVehicleByNumber(inventoryNumber);
        if (!vehicle)
        {
            throw EntityNotFoundException{ "vehicle #" + std::to_string(inventoryNumber) };
        }

        const std::uint64_t recordId = m_nextMaintenanceRecordId;
        vehicle->SendToMaintenance(recordId, workDescription, cost, date);
        ++m_nextMaintenanceRecordId;
        return recordId;
    }

    void FleetSystem::CompleteVehicleMaintenance(int inventoryNumber)
    {
        const auto vehicle = FindVehicleByNumber(inventoryNumber);
        if (!vehicle)
        {
            throw EntityNotFoundException{ "vehicle #" + std::to_string(inventoryNumber) };
        }

        vehicle->CompleteMaintenance();
    }

    void FleetSystem::RechargeElectricCar(int inventoryNumber)
    {
        const auto vehicle = FindVehicleByNumber(inventoryNumber);
        if (!vehicle)
        {
            throw EntityNotFoundException{ "vehicle #" + std::to_string(inventoryNumber) };
        }

        // Проверка типа на границе через dynamic_cast (ЛР 5)
        auto* electricCar = dynamic_cast<ElectricCar*>(vehicle.get());
        if (!electricCar)
        {
            throw RentalDomainException{
                "Vehicle #" + std::to_string(inventoryNumber) + " is not an electric car and cannot be recharged" };
        }

        electricCar->RechargeToFull();
    }

    std::shared_ptr<BaseVehicle> FleetSystem::FindVehicleByNumber(int inventoryNumber) const
    {
        return FindVehicle(m_fleet.Items(), inventoryNumber);
    }

    std::shared_ptr<BaseVehicle> FleetSystem::FindVehicleByModel(std::string_view model) const
    {
        return FindVehicle(m_fleet.Items(), model);
    }

    std::shared_ptr<Client> FleetSystem::FindClientById(std::uint64_t clientId) const
    {
        const auto it = std::ranges::find_if(m_clients, [clientId](const auto& client) {
            return client && client->GetId() == clientId;
            });

        return (it != m_clients.end()) ? *it : nullptr;
    }

    const RentalContract* FleetSystem::FindContractById(std::uint64_t contractId) const noexcept
    {
        const auto it = std::ranges::find_if(m_contracts, [contractId](const RentalContract& contract) {
            return contract.GetId() == contractId;
            });

        return (it != m_contracts.end()) ? &(*it) : nullptr;
    }

    std::vector<std::shared_ptr<BaseVehicle>> FleetSystem::GetAvailableVehicles() const
    {
        // Ленивое представление std::views::filter отбирает только доступные для аренды ТС (ЛР 7)
        auto availableView = m_fleet.Items() | std::views::filter([](const auto& vehicle) {
            return vehicle && vehicle->IsAvailableForRent();
            });

        std::vector<std::shared_ptr<BaseVehicle>> result{};
        for (const auto& vehicle : availableView)
        {
            result.push_back(vehicle);
        }

        return result;
    }

    std::vector<std::shared_ptr<BaseVehicle>> FleetSystem::GetVehiclesSortedByDailyRate() const
    {
        std::vector<std::shared_ptr<BaseVehicle>> sorted{ m_fleet.Items().begin(), m_fleet.Items().end() };

        // Сортировка через std::ranges::sort с лямбдой (ЛР 7)
        std::ranges::sort(sorted, [](const auto& lhs, const auto& rhs) {
            if (lhs->GetDailyRate() != rhs->GetDailyRate())
            {
                return lhs->GetDailyRate() < rhs->GetDailyRate();
            }
            return lhs->GetInventoryNumber() < rhs->GetInventoryNumber();
            });

        return sorted;
    }

    FleetStatistics FleetSystem::GetStatistics() const
    {
        FleetStatistics stats{};
        const auto vehicles = m_fleet.Items();

        stats.totalVehicles = vehicles.size();
        stats.availableVehicles = m_fleet.CountAvailable();
        stats.totalClients = m_clients.size();
        stats.totalContracts = m_contracts.size();

        if (stats.totalVehicles > 0)
        {
            // Расчёт процента через шаблонную функцию с концептом NumericValue (ЛР 6)
            stats.availabilityPercent = CalculatePercent(stats.availableVehicles, stats.totalVehicles);
        }

        std::vector<Money> maintenanceCosts{};
        for (const auto& vehicle : vehicles)
        {
            if (!vehicle)
            {
                continue;
            }

            if (vehicle->GetStatus() == VehicleStatus::eRented)
            {
                ++stats.rentedVehicles;
            }
            else if (vehicle->GetStatus() == VehicleStatus::eInMaintenance)
            {
                ++stats.inMaintenanceVehicles;
            }

            ++stats.vehiclesByKind[std::string{ vehicle->GetKind() }];

            for (const auto& record : vehicle->GetMaintenanceHistory())
            {
                maintenanceCosts.push_back(record.GetCost());
            }
        }

        std::vector<Money> completedRevenues{};
        std::vector<Money> penaltyAmounts{};

        for (const auto& contract : m_contracts)
        {
            if (contract.IsActive())
            {
                ++stats.activeContracts;
            }
            else
            {
                ++stats.completedContracts;
                completedRevenues.push_back(contract.GetTotalCost());
                penaltyAmounts.push_back(contract.GetPenaltyCost());
            }
        }

        // Агрегация денежных сумм через std::span (ЛР 7)
        stats.totalRevenue = SumAmounts(completedRevenues);
        stats.totalPenalties = SumAmounts(penaltyAmounts);
        stats.totalMaintenanceCost = SumAmounts(maintenanceCosts);

        return stats;
    }

    std::string FormatReturnOutcome(const ReturnOutcome& outcome)
    {
        return std::visit(
            Overloaded{
                [](const ReturnedAvailableOutcome& result) {
                    return "Contract #" + std::to_string(result.contractId)
                           + " completed. Vehicle #" + std::to_string(result.vehicleInventoryNumber)
                           + " passed inspection -> Available | overdue: " + std::to_string(result.overdueDays)
                           + " d | penalty: " + result.penaltyCost.ToString()
                           + " | total: " + result.totalCost.ToString();
                },
                [](const SentToMaintenanceOutcome& result) {
                    return "Contract #" + std::to_string(result.contractId)
                           + " completed. Vehicle #" + std::to_string(result.vehicleInventoryNumber)
                           + " exceeded 10000 km -> In Maintenance (Record #"
                           + std::to_string(result.maintenanceRecordId) + ", service cost: "
                           + result.maintenanceCost.ToString() + ") | overdue: "
                           + std::to_string(result.overdueDays) + " d | penalty: "
                           + result.penaltyCost.ToString() + " | total: " + result.totalCost.ToString();
                } },
            outcome);
    }

} // namespace rental