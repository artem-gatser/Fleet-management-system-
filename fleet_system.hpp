#pragma once

#include "base_vehicle.hpp"
#include "car.hpp"
#include "client.hpp"
#include "electric_car.hpp"
#include "find_vehicle.hpp"
#include "fleet_metrics.hpp"
#include "i_rental_pricing_policy.hpp"
#include "money.hpp"
#include "rental_catalog.hpp"
#include "rental_contract.hpp"
#include "truck.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace rental
{

    // Тип тарифной политики, выбираемый при оформлении договора аренды
    enum class PricingPolicyKind
    {
        eStandard = 0, // Стандартный тариф (100% ставка, 150% штраф за просрочку)
        eDiscount = 1, // Льготный тариф со скидкой 20%
        eLongTerm = 2  // Гибкий тариф на базе std::function: скидка 15% от 5 суток, фиксированный штраф
    };

    // Возвращает текстовое название тарифной политики на английском языке
    [[nodiscard]] std::string_view PricingPolicyKindToString(PricingPolicyKind kind) noexcept;

    // Исход возврата №1: ТС прошло проверку и переведено в статус Available
    struct ReturnedAvailableOutcome
    {
        std::uint64_t contractId{ 0 };
        int vehicleInventoryNumber{ 0 };
        std::uint32_t overdueDays{ 0 };
        Money penaltyCost{};
        Money totalCost{};
    };

    // Исход возврата №2: превышен межсервисный пробег 10 000 км, ТС автоматически отправлено на ТО (правило 4)
    struct SentToMaintenanceOutcome
    {
        std::uint64_t contractId{ 0 };
        int vehicleInventoryNumber{ 0 };
        std::uint32_t overdueDays{ 0 };
        Money penaltyCost{};
        Money totalCost{};
        std::uint64_t maintenanceRecordId{ 0 };
        Money maintenanceCost{};
    };

    // Вариантный тип результата приёмочного осмотра при возврате ТС (ЛР 7: std::variant)
    using ReturnOutcome = std::variant<ReturnedAvailableOutcome, SentToMaintenanceOutcome>;

    // Сводная статистика по автопарку, договорам и финансам
    struct FleetStatistics
    {
        std::size_t totalVehicles{ 0 };
        std::size_t availableVehicles{ 0 };
        std::size_t rentedVehicles{ 0 };
        std::size_t inMaintenanceVehicles{ 0 };
        double availabilityPercent{ 0.0 };

        std::size_t totalClients{ 0 };
        std::size_t totalContracts{ 0 };
        std::size_t activeContracts{ 0 };
        std::size_t completedContracts{ 0 };

        Money totalRevenue{};
        Money totalPenalties{};
        Money totalMaintenanceCost{};

        std::map<std::string, std::size_t> vehiclesByKind{}; // Упорядоченная сводка по видам ТС (std::map)
    };

    // Паттерн «Фасад»: центральный координатор системы управления автопарком пункта проката.
    // Объединяет каталог ТС, реестр клиентов, договоры аренды, политики расчёта и аналитику.
    class FleetSystem
    {
    private:
        static constexpr std::size_t DEFAULT_RATE_COUNT = 3;

        // Справочные базовые суточные ставки по категориям (Car, Truck, ElectricCar) в std::array (ЛР 7)
        static inline const std::array<Money, DEFAULT_RATE_COUNT> DEFAULT_DAILY_RATES{
            Money{ 3500 }, // Легковой автомобиль
            Money{ 6000 }, // Грузовой автомобиль
            Money{ 4500 }  // Электромобиль
        };

        RentalCatalog<BaseVehicle> m_fleet{ "Main Fleet" }; // Шаблонный каталог всех ТС
        std::vector<std::shared_ptr<Client>> m_clients{};   // Реестр клиентов пункта проката
        std::vector<RentalContract> m_contracts{};          // Реестр активных и завершённых договоров

        std::uint64_t m_nextClientId{ 1 };            // Счётчик ID клиентов
        std::uint64_t m_nextContractId{ 1 };          // Счётчик ID договоров аренды
        std::uint64_t m_nextMaintenanceRecordId{ 1 }; // Счётчик ID записей о ТО

        // Фабричный метод для создания стратегии расчёта по выбранному виду тарифа
        [[nodiscard]] static std::unique_ptr<IRentalPricingPolicy> CreatePricingPolicy(PricingPolicyKind kind);

        // Внутренний поиск договора по ID (возвращает nullptr, если не найден)
        [[nodiscard]] RentalContract* FindContractMutable(std::uint64_t contractId) noexcept;

    public:
        FleetSystem() = default;
        FleetSystem(const FleetSystem&) = delete;
        FleetSystem& operator=(const FleetSystem&) = delete;
        FleetSystem(FleetSystem&&) noexcept = default;
        FleetSystem& operator=(FleetSystem&&) noexcept = default;
        ~FleetSystem() = default;

        // Возвращает окно std::span на справочные суточные ставки
        [[nodiscard]] static std::span<const Money> GetDefaultDailyRates() noexcept
        {
            return DEFAULT_DAILY_RATES;
        }

        // Наполняет систему стартовым набором ТС и клиентов для работы и демонстрации
        void SeedDemoData();

        // Регистрация транспортных средств разных типов в автопарке
        [[nodiscard]] int RegisterCar(std::string_view model, double mileageKm, Money dailyRate,
            int passengerCapacity);
        [[nodiscard]] int RegisterTruck(std::string_view model, double mileageKm, Money dailyRate,
            double loadCapacityTons);
        [[nodiscard]] int RegisterElectricCar(std::string_view model, double mileageKm, Money dailyRate,
            double batteryLevelPercent, double batteryHealthPercent = 100.0);

        // Клонирует существующее ТС с помощью паттерна «Прототип» (BaseVehicle::Clone) и добавляет в парк
        [[nodiscard]] int CloneVehicleToFleet(int sourceInventoryNumber);

        // Регистрация нового клиента
        [[nodiscard]] std::uint64_t RegisterClient(std::string_view fullName, std::uint32_t age,
            std::uint32_t driverExperienceYears);

        // Оформление нового договора аренды со строгой проверкой правил 1–4
        [[nodiscard]] std::uint64_t CreateRental(std::uint64_t clientId, int vehicleInventoryNumber,
            std::uint32_t plannedDays,
            PricingPolicyKind policyKind = PricingPolicyKind::eStandard);

        // Приём возврата ТС: осмотр, обновление пробега/заряда, расчёт штрафа (правило 5),
        // авто-отправка на ТО при превышении 10 000 км (правило 4) и закрытие договора (правило 6).
        [[nodiscard]] ReturnOutcome ReturnVehicle(std::uint64_t contractId, std::uint32_t actualDays,
            double addedMileageKm, std::string_view inspectionDate,
            std::optional<double> updatedBatteryPercent = std::nullopt);

        // Динамическая смена тарифной политики у активного договора (для закрытого бросит ContractImmutableException)
        void ChangeContractPricingPolicy(std::uint64_t contractId, PricingPolicyKind newPolicyKind);

        // Ручная отправка ТС на внеплановое ТО
        std::uint64_t SendVehicleToMaintenance(int inventoryNumber, std::string_view workDescription,
            Money cost, std::string_view date);

        // Завершение ТО и возврат ТС в статус Available
        void CompleteVehicleMaintenance(int inventoryNumber);

        // Зарядка электромобиля до 100% (проверка типа через dynamic_cast)
        void RechargeElectricCar(int inventoryNumber);

        // Поиск сущностей (использует перегруженный FindVehicle)
        [[nodiscard]] std::shared_ptr<BaseVehicle> FindVehicleByNumber(int inventoryNumber) const;
        [[nodiscard]] std::shared_ptr<BaseVehicle> FindVehicleByModel(std::string_view model) const;
        [[nodiscard]] std::shared_ptr<Client> FindClientById(std::uint64_t clientId) const;
        [[nodiscard]] const RentalContract* FindContractById(std::uint64_t contractId) const noexcept;

        // Доступ к коллекциям системы
        [[nodiscard]] std::span<const std::shared_ptr<BaseVehicle>> GetAllVehicles() const noexcept
        {
            return m_fleet.Items();
        }

        [[nodiscard]] std::span<const std::shared_ptr<Client>> GetAllClients() const noexcept
        {
            return m_clients;
        }

        [[nodiscard]] std::span<const RentalContract> GetAllContracts() const noexcept
        {
            return m_contracts;
        }

        // Выборки и сортировки с использованием std::views и std::ranges (ЛР 7)
        [[nodiscard]] std::vector<std::shared_ptr<BaseVehicle>> GetAvailableVehicles() const;
        [[nodiscard]] std::vector<std::shared_ptr<BaseVehicle>> GetVehiclesSortedByDailyRate() const;

        // Вычисляет сводную статистику по автопарку
        [[nodiscard]] FleetStatistics GetStatistics() const;
    };

    // Форматирует исход возврата (std::variant) в читаемую строку с помощью std::visit
    [[nodiscard]] std::string FormatReturnOutcome(const ReturnOutcome& outcome);

} // namespace rental