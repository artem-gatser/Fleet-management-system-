#include "console_ui.hpp"

#include "rental_exceptions.hpp"

#include <exception>
#include <iomanip>
#include <iostream>
#include <limits>
#include <optional>
#include <sstream>

namespace rental
{

    void ConsoleUI::PrintSeparator()
    {
        std::cout << "------------------------------------------------------------------------\n";
    }

    void ConsoleUI::PrintMenu()
    {
        PrintSeparator();
        std::cout << "FLEET MANAGEMENT SYSTEM - MAIN MENU\n";
        PrintSeparator();
        std::cout << " 1. Show all vehicles (sorted by inventory # or daily rate)\n";
        std::cout << " 2. Show available vehicles only\n";
        std::cout << " 3. Show all clients\n";
        std::cout << " 4. Show all rental contracts\n";
        std::cout << " 5. Issue rental (create contract)\n";
        std::cout << " 6. Return vehicle (inspection, penalty, auto-maintenance)\n";
        std::cout << " 7. Maintenance & electric car charging\n";
        std::cout << " 8. Show vehicle maintenance history\n";
        std::cout << " 9. Register new client / Clone vehicle (Prototype)\n";
        std::cout << "10. Show fleet statistics & analytics\n";
        std::cout << "11. Run automated domain scenarios (Scenarios 1-3 & Rules 1-6)\n";
        std::cout << " 0. Exit\n";
        PrintSeparator();
    }

    std::string ConsoleUI::ReadLine(std::string_view prompt)
    {
        std::string input{};
        while (true)
        {
            std::cout << prompt;
            if (!std::getline(std::cin, input))
            {
                return {};
            }

            if (!input.empty())
            {
                return input;
            }

            std::cout << "Input must not be empty. Please try again.\n";
        }
    }

    int ConsoleUI::ReadInt(std::string_view prompt)
    {
        while (true)
        {
            std::cout << prompt;
            std::string line{};
            if (!std::getline(std::cin, line))
            {
                return 0;
            }

            std::istringstream stream{ line };
            int value{ 0 };
            char extra{};
            if ((stream >> value) && !(stream >> extra))
            {
                return value;
            }

            std::cout << "Invalid integer value. Please try again.\n";
        }
    }

    std::uint32_t ConsoleUI::ReadUint32(std::string_view prompt)
    {
        while (true)
        {
            std::cout << prompt;
            std::string line{};
            if (!std::getline(std::cin, line))
            {
                return 0;
            }

            std::istringstream stream{ line };
            std::int64_t value{ 0 };
            char extra{};
            if ((stream >> value) && !(stream >> extra) && value >= 0
                && value <= std::numeric_limits<std::uint32_t>::max())
            {
                return static_cast<std::uint32_t>(value);
            }

            std::cout << "Invalid non-negative integer value. Please try again.\n";
        }
    }

    std::uint64_t ConsoleUI::ReadUint64(std::string_view prompt)
    {
        while (true)
        {
            std::cout << prompt;
            std::string line{};
            if (!std::getline(std::cin, line))
            {
                return 0;
            }

            std::istringstream stream{ line };
            std::int64_t value{ 0 };
            char extra{};
            if ((stream >> value) && !(stream >> extra) && value >= 0)
            {
                return static_cast<std::uint64_t>(value);
            }

            std::cout << "Invalid non-negative ID value. Please try again.\n";
        }
    }

    double ConsoleUI::ReadDouble(std::string_view prompt)
    {
        while (true)
        {
            std::cout << prompt;
            std::string line{};
            if (!std::getline(std::cin, line))
            {
                return 0.0;
            }

            std::istringstream stream{ line };
            double value{ 0.0 };
            char extra{};
            if ((stream >> value) && !(stream >> extra))
            {
                return value;
            }

            std::cout << "Invalid floating-point number. Please try again.\n";
        }
    }

    PricingPolicyKind ConsoleUI::ReadPricingPolicy()
    {
        std::cout << "Select pricing policy:\n";
        std::cout << "  1. Standard (100% rate, 150% late penalty)\n";
        std::cout << "  2. Discount (-20%, 120% late penalty)\n";
        std::cout << "  3. Long-Term (-15% for 5+ days, 2000 rub./day penalty)\n";

        while (true)
        {
            const int choice = ReadInt("Policy [1-3]: ");
            switch (choice)
            {
            case 1:
                return PricingPolicyKind::eStandard;
            case 2:
                return PricingPolicyKind::eDiscount;
            case 3:
                return PricingPolicyKind::eLongTerm;
            default:
                std::cout << "Please enter 1, 2, or 3.\n";
                break;
            }
        }
    }

    void ConsoleUI::HandleShowFleet() const
    {
        const int mode = ReadInt("Sort by: 1 - Inventory #, 2 - Daily rate: ");
        std::cout << "\n--- FLEET CATALOG ---\n";

        if (mode == 2)
        {
            const auto sorted = m_system.GetVehiclesSortedByDailyRate();
            for (const auto& vehicle : sorted)
            {
                std::cout << "  " << *vehicle << "\n";
            }
        }
        else
        {
            for (const auto& vehicle : m_system.GetAllVehicles())
            {
                std::cout << "  " << *vehicle << "\n";
            }
        }
    }

    void ConsoleUI::HandleShowAvailableVehicles() const
    {
        const auto available = m_system.GetAvailableVehicles();
        std::cout << "\n--- AVAILABLE VEHICLES (" << available.size() << ") ---\n";

        if (available.empty())
        {
            std::cout << "  No vehicles are currently available for rent.\n";
            return;
        }

        for (const auto& vehicle : available)
        {
            std::cout << "  " << *vehicle << "\n";
        }
    }

    void ConsoleUI::HandleShowClients() const
    {
        const auto clients = m_system.GetAllClients();
        std::cout << "\n--- REGISTERED CLIENTS (" << clients.size() << ") ---\n";

        for (const auto& client : clients)
        {
            std::cout << "  " << *client << "\n";
        }
    }

    void ConsoleUI::HandleShowContracts() const
    {
        const auto contracts = m_system.GetAllContracts();
        std::cout << "\n--- RENTAL CONTRACTS (" << contracts.size() << ") ---\n";

        if (contracts.empty())
        {
            std::cout << "  No rental contracts have been created yet.\n";
            return;
        }

        for (const auto& contract : contracts)
        {
            std::cout << "  " << contract << "\n";
        }
    }

    void ConsoleUI::HandleCreateRental()
    {
        HandleShowClients();
        HandleShowAvailableVehicles();

        const std::uint64_t clientId = ReadUint64("\nEnter client ID: ");
        const int inventoryNumber = ReadInt("Enter vehicle inventory #: ");
        const std::uint32_t days = ReadUint32("Enter planned rental duration (days): ");
        const PricingPolicyKind kind = ReadPricingPolicy();

        const std::uint64_t contractId = m_system.CreateRental(clientId, inventoryNumber, days, kind);
        const RentalContract* created = m_system.FindContractById(contractId);

        std::cout << "\n[OK] Rental contract successfully created:\n";
        if (created)
        {
            std::cout << "  " << *created << "\n";
        }
    }

    void ConsoleUI::HandleReturnVehicle()
    {
        HandleShowContracts();

        const std::uint64_t contractId = ReadUint64("\nEnter active contract ID to close: ");
        const std::uint32_t actualDays = ReadUint32("Enter actual rental duration (days): ");
        const double addedMileageKm = ReadDouble("Enter driven distance (km): ");
        const std::string date = ReadLine("Enter inspection date (e.g. 2026-12-17): ");

        // Проверяем, является ли арендованное ТС электромобилем, чтобы запросить остаток заряда
        std::optional<double> updatedBattery{};
        if (const RentalContract* contract = m_system.FindContractById(contractId))
        {
            if (const auto vehicle = contract->LockVehicle())
            {
                if (dynamic_cast<const ElectricCar*>(vehicle.get()) != nullptr)
                {
                    updatedBattery = ReadDouble("Enter remaining battery level (%): ");
                }
            }
        }

        const ReturnOutcome outcome =
            m_system.ReturnVehicle(contractId, actualDays, addedMileageKm, date, updatedBattery);

        std::cout << "\n[OK] " << FormatReturnOutcome(outcome) << "\n";
    }

    void ConsoleUI::HandleMaintenanceAndCharging()
    {
        std::cout << "\n1. Send vehicle to manual maintenance\n";
        std::cout << "2. Complete vehicle maintenance\n";
        std::cout << "3. Recharge electric car to 100%\n";

        const int choice = ReadInt("Select action [1-3]: ");
        const int inventoryNumber = ReadInt("Enter vehicle inventory #: ");

        if (choice == 1)
        {
            const std::string desc = ReadLine("Enter maintenance description: ");
            const int costRubles = ReadInt("Enter maintenance cost (rubles): ");
            const std::string date = ReadLine("Enter maintenance date (e.g. 2026-12-17): ");

            const std::uint64_t recordId =
                m_system.SendVehicleToMaintenance(inventoryNumber, desc, Money{ costRubles }, date);
            std::cout << "[OK] Vehicle #" << inventoryNumber
                << " sent to maintenance (Record #" << recordId << ").\n";
        }
        else if (choice == 2)
        {
            m_system.CompleteVehicleMaintenance(inventoryNumber);
            std::cout << "[OK] Maintenance completed. Vehicle #" << inventoryNumber
                << " is now Available.\n";
        }
        else if (choice == 3)
        {
            m_system.RechargeElectricCar(inventoryNumber);
            std::cout << "[OK] Electric car #" << inventoryNumber << " recharged to 100%.\n";
        }
        else
        {
            std::cout << "Unknown action.\n";
        }
    }

    void ConsoleUI::HandleShowMaintenanceHistory() const
    {
        const int inventoryNumber = ReadInt("Enter vehicle inventory #: ");
        const auto vehicle = m_system.FindVehicleByNumber(inventoryNumber);
        if (!vehicle)
        {
            throw EntityNotFoundException{ "vehicle #" + std::to_string(inventoryNumber) };
        }

        const auto history = vehicle->GetMaintenanceHistory();
        std::cout << "\n--- MAINTENANCE HISTORY FOR " << vehicle->GetModel()
            << " (#" << vehicle->GetInventoryNumber() << ") ---\n";

        if (history.empty())
        {
            std::cout << "  No maintenance records found.\n";
            return;
        }

        for (const auto& record : history)
        {
            std::cout << "  " << record << "\n";
        }
    }

    void ConsoleUI::HandleRegisterClientOrCloneVehicle()
    {
        std::cout << "\n1. Register new client\n";
        std::cout << "2. Clone existing vehicle into fleet (Prototype pattern)\n";
        const int choice = ReadInt("Select action [1-2]: ");

        if (choice == 1)
        {
            const std::string name = ReadLine("Enter client full name: ");
            const std::uint32_t age = ReadUint32("Enter client age: ");
            const std::uint32_t expYears = ReadUint32("Enter driving experience (years): ");

            const std::uint64_t newId = m_system.RegisterClient(name, age, expYears);
            std::cout << "[OK] Registered client #" << newId << ".\n";
        }
        else if (choice == 2)
        {
            const int sourceId = ReadInt("Enter source vehicle inventory #: ");
            const int clonedId = m_system.CloneVehicleToFleet(sourceId);
            const auto cloned = m_system.FindVehicleByNumber(clonedId);
            std::cout << "[OK] Cloned vehicle #" << sourceId << " -> new inventory #" << clonedId << ":\n";
            if (cloned)
            {
                std::cout << "  " << *cloned << "\n";
            }
        }
        else
        {
            std::cout << "Unknown action.\n";
        }
    }

    void ConsoleUI::HandleShowStatistics() const
    {
        const FleetStatistics stats = m_system.GetStatistics();

        std::cout << "\n--- FLEET STATISTICS ---\n";
        std::cout << std::fixed << std::setprecision(1);
        std::cout << "  Vehicles total:      " << stats.totalVehicles
            << " (available: " << stats.availableVehicles
            << " [" << stats.availabilityPercent << "%]"
            << ", rented: " << stats.rentedVehicles
            << ", in maintenance: " << stats.inMaintenanceVehicles << ")\n";

        std::cout << "  Vehicles by type:    ";
        for (const auto& [kind, count] : stats.vehiclesByKind)
        {
            std::cout << kind << "=" << count << " ";
        }
        std::cout << "\n";

        std::cout << "  Clients registered:  " << stats.totalClients << "\n";
        std::cout << "  Contracts total:     " << stats.totalContracts
            << " (active: " << stats.activeContracts
            << ", completed: " << stats.completedContracts << ")\n";
        std::cout << "  Completed revenue:   " << stats.totalRevenue << "\n";
        std::cout << "  Late penalties:      " << stats.totalPenalties << "\n";
        std::cout << "  Maintenance costs:   " << stats.totalMaintenanceCost << "\n";
    }

    void ConsoleUI::HandleRunDomainScenarios() const
    {
        // Используем изолированный экземпляр FleetSystem, чтобы не портить текущие данные пользователя
        FleetSystem sandbox{};

        std::cout << "\n========================================================================\n";
        std::cout << "AUTOMATED VERIFICATION OF DOMAIN SCENARIOS (1-3) AND BUSINESS RULES (1-6)\n";
        std::cout << "========================================================================\n";

        // Подготовка сущностей для сценариев
        const int carId = sandbox.RegisterCar("Toyota Camry", 15000.0, Money{ 3500 }, 5);
        const int truckId = sandbox.RegisterTruck("Volvo FH16", 40000.0, Money{ 6000 }, 18.0);
        const int evOkId = sandbox.RegisterElectricCar("Hyundai Ioniq 5", 9600.0, Money{ 4500 }, 85.0, 97.0);
        const int evLowId = sandbox.RegisterElectricCar("Tesla Model 3", 12000.0, Money{ 5000 }, 15.0, 95.0);

        const std::uint64_t expClientId = sandbox.RegisterClient("Ivan Petrov", 31, 7);
        const std::uint64_t youngClientId = sandbox.RegisterClient("Alexey Smirnov", 20, 1);

        // --- СЦЕНАРИЙ 1: Успешное оформление и завершение аренды легкового авто на 3 суток ---
        std::cout << "\n[Scenario 1] Successful car rental (3 days) and clean return:\n";
        const std::uint64_t c1 = sandbox.CreateRental(expClientId, carId, 3, PricingPolicyKind::eStandard);
        std::cout << "  Created: " << *sandbox.FindContractById(c1) << "\n";
        std::cout << "  Vehicle state during rent: " << *sandbox.FindVehicleByNumber(carId) << "\n";
        const ReturnOutcome r1 = sandbox.ReturnVehicle(c1, 3, 240.0, "2026-12-17");
        std::cout << "  Return:  " << FormatReturnOutcome(r1) << "\n";
        std::cout << "  Vehicle state after return: " << *sandbox.FindVehicleByNumber(carId) << "\n";

        // --- СЦЕНАРИЙ 2: Отказ в аренде грузовика из-за стажа 1 год < 3 лет (Правило 1) ---
        std::cout << "\n[Scenario 2 / Rule 1] Truck rental denied for client with 1-year experience:\n";
        try
        {
            (void)sandbox.CreateRental(youngClientId, truckId, 2, PricingPolicyKind::eStandard);
        }
        catch (const InsufficientExperienceException& ex)
        {
            std::cout << "  [DENIED AS EXPECTED] " << ex.what() << "\n";
            std::cout << "  Truck remains: "
                << VehicleStatusToString(sandbox.FindVehicleByNumber(truckId)->GetStatus()) << "\n";
        }

        // --- СЦЕНАРИЙ 3: Возврат электромобиля с превышением пробега 10 000 км и авто-ТО (Правило 4) ---
        std::cout << "\n[Scenario 3 / Rules 4 & 5] Electric car overdue return + >10000 km auto-maintenance:\n";
        const std::uint64_t c3 = sandbox.CreateRental(expClientId, evOkId, 2, PricingPolicyKind::eStandard);
        // Прибавляем 10 200 км (превышает интервал 10 000 км с последнего ТО) и возвращаем на 4-й день (2 дня просрочки)
        const ReturnOutcome r3 = sandbox.ReturnVehicle(c3, 4, 10200.0, "2026-12-17", 42.0);
        std::cout << "  Return:  " << FormatReturnOutcome(r3) << "\n";
        std::cout << "  EV state: " << *sandbox.FindVehicleByNumber(evOkId) << "\n";
        for (const auto& record : sandbox.FindVehicleByNumber(evOkId)->GetMaintenanceHistory())
        {
            std::cout << "  Auto-created record: " << record << "\n";
        }

        // Проверка Правила 2: попытка арендовать ТС, находящееся на ТО
        std::cout << "\n[Rule 2] Attempt to rent vehicle currently In Maintenance:\n";
        try
        {
            (void)sandbox.CreateRental(expClientId, evOkId, 1, PricingPolicyKind::eStandard);
        }
        catch (const VehicleUnavailableException& ex)
        {
            std::cout << "  [DENIED AS EXPECTED] " << ex.what() << "\n";
        }

        // Проверка Правила 3: электромобиль с зарядом 15% (< 20%) не допускается к выдаче
        std::cout << "\n[Rule 3] Attempt to rent electric car with 15% battery (< 20%):\n";
        try
        {
            (void)sandbox.CreateRental(expClientId, evLowId, 1, PricingPolicyKind::eStandard);
        }
        catch (const LowBatteryException& ex)
        {
            std::cout << "  [DENIED AS EXPECTED] " << ex.what() << "\n";
        }

        // Проверка Правила 6: попытка изменить закрытый договор
        std::cout << "\n[Rule 6] Attempt to modify completed contract #" << c1 << ":\n";
        try
        {
            sandbox.ChangeContractPricingPolicy(c1, PricingPolicyKind::eDiscount);
        }
        catch (const ContractImmutableException& ex)
        {
            std::cout << "  [DENIED AS EXPECTED] " << ex.what() << "\n";
        }

        // Сводка по тестовому прогону
        const FleetStatistics stats = sandbox.GetStatistics();
        std::cout << "\n[Sandbox Summary] Revenue: " << stats.totalRevenue
            << " | Penalties: " << stats.totalPenalties
            << " | Maintenance: " << stats.totalMaintenanceCost << "\n";
    }

    void ConsoleUI::Run()
    {
        bool isRunning = true;
        while (isRunning)
        {
            PrintMenu();
            const int choice = ReadInt("Select option [0-11]: ");

            try
            {
                switch (choice)
                {
                case 1:
                    HandleShowFleet();
                    break;
                case 2:
                    HandleShowAvailableVehicles();
                    break;
                case 3:
                    HandleShowClients();
                    break;
                case 4:
                    HandleShowContracts();
                    break;
                case 5:
                    HandleCreateRental();
                    break;
                case 6:
                    HandleReturnVehicle();
                    break;
                case 7:
                    HandleMaintenanceAndCharging();
                    break;
                case 8:
                    HandleShowMaintenanceHistory();
                    break;
                case 9:
                    HandleRegisterClientOrCloneVehicle();
                    break;
                case 10:
                    HandleShowStatistics();
                    break;
                case 11:
                    HandleRunDomainScenarios();
                    break;
                case 0:
                    isRunning = false;
                    std::cout << "Exiting Fleet Management System.\n";
                    break;
                default:
                    std::cout << "Unknown menu option. Please enter a number from 0 to 11.\n";
                    break;
                }
            }
            catch (const RentalDomainException& ex)
            {
                std::cout << "\n[DOMAIN RULE ERROR] " << ex.what() << "\n";
            }
            catch (const InvalidRentalParameterException& ex)
            {
                std::cout << "\n[INVALID INPUT] " << ex.what() << "\n";
            }
            catch (const std::exception& ex)
            {
                std::cout << "\n[ERROR] " << ex.what() << "\n";
            }
        }
    }

} // namespace rental