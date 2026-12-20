#pragma once

#include "fleet_system.hpp"

#include <cstdint>
#include <string>
#include <string_view>

namespace rental
{

    // Консольный пользовательский интерфейс прототипа системы управления автопарком.
    // Полностью отделён от предметной логики и обращается к системе через фасад FleetSystem.
    class ConsoleUI
    {
    private:
        FleetSystem& m_system; // Ссылка на экземпляр фасада системы

        // Вспомогательные методы форматирования и безопасного чтения пользовательского ввода
        static void PrintSeparator();
        static void PrintMenu();

        [[nodiscard]] static std::string ReadLine(std::string_view prompt);
        [[nodiscard]] static int ReadInt(std::string_view prompt);
        [[nodiscard]] static std::uint32_t ReadUint32(std::string_view prompt);
        [[nodiscard]] static std::uint64_t ReadUint64(std::string_view prompt);
        [[nodiscard]] static double ReadDouble(std::string_view prompt);
        [[nodiscard]] static PricingPolicyKind ReadPricingPolicy();

        // Обработчики пунктов интерактивного меню
        void HandleShowFleet() const;
        void HandleShowAvailableVehicles() const;
        void HandleShowClients() const;
        void HandleShowContracts() const;
        void HandleCreateRental();
        void HandleReturnVehicle();
        void HandleMaintenanceAndCharging();
        void HandleShowMaintenanceHistory() const;
        void HandleRegisterClientOrCloneVehicle();
        void HandleShowStatistics() const;

        // Автоматический прогон всех 3 сценариев предметной области и проверки правил 1–6
        void HandleRunDomainScenarios() const;

    public:
        explicit ConsoleUI(FleetSystem& system) noexcept
            : m_system{ system }
        {}

        ConsoleUI() = delete;
        ConsoleUI(const ConsoleUI&) = delete;
        ConsoleUI& operator=(const ConsoleUI&) = delete;
        ConsoleUI(ConsoleUI&&) = delete;
        ConsoleUI& operator=(ConsoleUI&&) = delete;
        ~ConsoleUI() = default;

        // Запускает главный цикл консольного меню
        void Run();
    };

} // namespace rental