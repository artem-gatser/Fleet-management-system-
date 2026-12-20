#pragma once

#include "i_rentable.hpp"
#include "maintenance_record.hpp"
#include "money.hpp"

#include <compare>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <ostream>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace rental
{

    // Рабочий статус транспортного средства в жизненном цикле пункта проката
    enum class VehicleStatus
    {
        eAvailable = 0, // Свободно и готово к аренде
        eRented = 1, // Находится в активной аренде у клиента
        eUnderInspection = 2, // Возвращено клиентом, проходит приёмку менеджером
        eInMaintenance = 3  // Находится на техническом обслуживании (заблокировано для аренды)
    };

    // Возвращает текстовое название статуса ТС на английском языке
    [[nodiscard]] std::string_view VehicleStatusToString(VehicleStatus status) noexcept;

    // Абстрактный базовый класс для всех транспортных средств автопарка.
    // Реализует контракт IRentable, композицию с MaintenanceRecord, паттерны «Прототип» и «Шаблонный метод».
    class BaseVehicle : public IRentable
    {
    private:
        inline static int s_lastInventoryNumber{ 0 };         // Последний выданный инвентарный номер
        inline static std::size_t s_totalCreatedVehicles{ 0 }; // Общее число созданных объектов ТС

        int m_inventoryNumber{ 0 };                            // Уникальный инвентарный номер ТС
        std::string m_model{};                                 // Марка и модель транспортного средства
        double m_mileageKm{ 0.0 };                             // Общий пробег в километрах
        double m_lastMaintenanceMileageKm{ 0.0 };              // Пробег на момент последнего ТО
        Money m_dailyRate{};                                   // Суточная ставка аренды
        VehicleStatus m_status{ VehicleStatus::eAvailable };   // Текущий рабочий статус
        std::vector<MaintenanceRecord> m_maintenanceHistory{}; // Композиция: история записей о ТО

    protected:
        static constexpr double MAINTENANCE_INTERVAL_KM = 10000.0; // Правило 4: межсервисный интервал (км)
        static constexpr std::uint32_t MIN_RENTER_AGE = 18;      // Минимальный возраст арендатора

        // Копирование и перемещение защищены (protected) для предотвращения срезки (slicing) снаружи;
        // наследники используют их при реализации полиморфного Clone().
        BaseVehicle(const BaseVehicle& other);
        BaseVehicle& operator=(const BaseVehicle& other);
        BaseVehicle(BaseVehicle&&) noexcept = default;
        BaseVehicle& operator=(BaseVehicle&&) noexcept = default;

        // Формирует общую шапку описания ТС для наследников
        [[nodiscard]] std::string Header() const;

        // Хук паттерна «Шаблонный метод»: специфические проверки допуска клиента и состояния ТС
        virtual void ValidateSpecificRentRules(const Client& client) const;

    public:
        // Конструктор с валидацией основных параметров ТС
        BaseVehicle(std::string_view model, double mileageKm, Money dailyRate);

        BaseVehicle() = delete;
        ~BaseVehicle() override = default;

        // Статические методы учёта инвентарных номеров и количества созданных ТС
        [[nodiscard]] static int NextInventoryNumber() noexcept;
        [[nodiscard]] static std::size_t GetTotalCreatedVehicles() noexcept;

        // Паттерн «Прототип»: полиморфное глубокое копирование конкретного наследника
        [[nodiscard]] virtual std::unique_ptr<BaseVehicle> Clone() const = 0;

        // Возвращает тип транспортного средства ("Car", "Truck", "ElectricCar")
        [[nodiscard]] virtual std::string_view GetKind() const noexcept = 0;

        // Вычисляет базовую стоимость планового ТО для данного типа ТС
        [[nodiscard]] virtual Money CalculateServiceCost() const = 0;

        // Формирует полное текстовое описание ТС (переопределяется в наследниках)
        [[nodiscard]] virtual std::string Describe() const;

        // Паттерн «Шаблонный метод»: проверяет общие и специфические правила перед выдачей
        void ValidateForRent(const Client& client) const;

        // Реализация контракта IRentable
        void RentTo(const Client& client) override;
        void BeginReturnInspection() override;
        [[nodiscard]] bool IsAvailableForRent() const noexcept override;

        // Завершает приёмочный осмотр после возврата:
        // прибавляет пробег и при превышении 10 000 км переводит ТС на ТО с созданием записи (правило 4).
        // Возвращает true, если транспорт был автоматически отправлен на техобслуживание.
        bool CompleteReturnInspection(double addedMileageKm, std::uint64_t maintenanceRecordId,
            std::string_view inspectionDate);

        // Вручную отправляет ТС на внеплановое ТО и создаёт запись о работах
        void SendToMaintenance(std::uint64_t recordId, std::string_view workDescription, Money cost,
            std::string_view date);

        // Завершает техническое обслуживание: обновляет отметку пробега и переводит ТС в Available
        void CompleteMaintenance();

        // Проверяет, превышен ли межсервисный интервал пробега (10 000 км)
        [[nodiscard]] bool NeedsMaintenance() const noexcept;

        // Геттеры атрибутов транспортного средства
        [[nodiscard]] int GetInventoryNumber() const noexcept
        {
            return m_inventoryNumber;
        }

        [[nodiscard]] std::string_view GetModel() const noexcept
        {
            return m_model;
        }

        [[nodiscard]] double GetMileageKm() const noexcept
        {
            return m_mileageKm;
        }

        [[nodiscard]] double GetMileageSinceLastMaintenanceKm() const noexcept
        {
            return m_mileageKm - m_lastMaintenanceMileageKm;
        }

        [[nodiscard]] Money GetDailyRate() const noexcept
        {
            return m_dailyRate;
        }

        [[nodiscard]] VehicleStatus GetStatus() const noexcept
        {
            return m_status;
        }

        // Возвращает неизменяемое представление (std::span) на историю записей о ТО
        [[nodiscard]] std::span<const MaintenanceRecord> GetMaintenanceHistory() const noexcept
        {
            return m_maintenanceHistory;
        }

        // Операторы сравнения по уникальному инвентарному номеру
        [[nodiscard]] bool operator==(const BaseVehicle& other) const noexcept
        {
            return m_inventoryNumber == other.m_inventoryNumber;
        }

        [[nodiscard]] auto operator<=>(const BaseVehicle& other) const noexcept
        {
            return m_inventoryNumber <=> other.m_inventoryNumber;
        }
    };

    // Полиморфный оператор вывода ТС в поток через виртуальный метод Describe()
    std::ostream& operator<<(std::ostream& out, const BaseVehicle& vehicle);

} // namespace rental