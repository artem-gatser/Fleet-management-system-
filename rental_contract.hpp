#pragma once

#include "base_vehicle.hpp"
#include "client.hpp"
#include "i_rental_pricing_policy.hpp"
#include "money.hpp"

#include <cstdint>
#include <memory>
#include <ostream>
#include <string>
#include <string_view>

namespace rental
{

    // Состояние договора аренды
    enum class ContractState
    {
        eActive = 0, // Договор действует, аренда продолжается
        eCompleted = 1  // Договор закрыт и заблокирован от изменений (правило 6)
    };

    // Возвращает текстовое название состояния договора на английском языке
    [[nodiscard]] std::string_view ContractStateToString(ContractState state) noexcept;

    // Договор аренды между пунктом проката и клиентом.
    // Связан с Client и BaseVehicle отношением агрегации (std::weak_ptr)
    // и владеет стратегией расчёта стоимости через std::unique_ptr.
    class RentalContract
    {
    private:
        std::uint64_t m_contractId{ 0 };                // Уникальный идентификатор договора
        std::weak_ptr<Client> m_client{};               // Агрегация: наблюдатель за клиентом
        std::uint64_t m_clientId{ 0 };                  // Зафиксированный ID клиента
        std::string m_clientNameSnapshot{};             // Зафиксированное ФИО клиента для истории

        std::weak_ptr<BaseVehicle> m_vehicle{};         // Агрегация: наблюдатель за арендованным ТС
        int m_vehicleInventoryNumber{ 0 };              // Зафиксированный инвентарный номер ТС
        std::string m_vehicleModelSnapshot{};           // Зафиксированная модель ТС для истории

        Money m_dailyRate{};                            // Суточная ставка на момент оформления договора
        std::uint32_t m_plannedDays{ 0 };               // Планируемая длительность аренды (суток)
        std::uint32_t m_actualDays{ 0 };                // Фактическая длительность аренды (суток)
        std::uint32_t m_overdueDays{ 0 };               // Количество дней просрочки возврата

        Money m_baseCost{};                             // Базовая стоимость за плановый срок
        Money m_penaltyCost{};                          // Штраф за просрочку (правило 5)
        Money m_totalCost{};                            // Итоговая стоимость договора

        ContractState m_state{ ContractState::eActive };        // Текущее состояние договора
        std::unique_ptr<IRentalPricingPolicy> m_pricingPolicy{}; // Стратегия расчёта тарифа и штрафа

        // Правило 6: выбрасывает ContractImmutableException, если договор уже завершён
        void EnsureActive() const;

        // Пересчитывает базовую и итоговую стоимость по текущей политике
        void RecalculatePlannedCost();

    public:
        // Конструктор договора аренды (принимает shared_ptr, сохраняет как weak_ptr — агрегация)
        RentalContract(std::uint64_t contractId, const std::shared_ptr<Client>& client,
            const std::shared_ptr<BaseVehicle>& vehicle, std::uint32_t plannedDays,
            std::unique_ptr<IRentalPricingPolicy> pricingPolicy);

        // Копирование запрещено из-за владения стратегией через unique_ptr; перемещение разрешено
        RentalContract() = delete;
        RentalContract(const RentalContract&) = delete;
        RentalContract& operator=(const RentalContract&) = delete;
        RentalContract(RentalContract&&) noexcept = default;
        RentalContract& operator=(RentalContract&&) noexcept = default;
        ~RentalContract() = default;

        // Динамическое конфигурирование стратегии расчёта (запрещено для закрытого договора — правило 6)
        void SetPricingPolicy(std::unique_ptr<IRentalPricingPolicy> newPolicy);

        // Изменение планового срока аренды (запрещено для закрытого договора — правило 6)
        void UpdatePlannedDays(std::uint32_t newPlannedDays);

        // Перепривязка клиента (запрещена для закрытого договора — правило 6)
        void ReassignClient(const std::shared_ptr<Client>& newClient);

        // Перепривязка транспортного средства (запрещена для закрытого договора — правило 6)
        void ReassignVehicle(const std::shared_ptr<BaseVehicle>& newVehicle);

        // Завершает договор: начисляет штраф при actualDays > plannedDays (правило 5)
        // и переводит договор в неизменяемое состояние Completed (правило 6).
        Money Complete(std::uint32_t actualDays);

        // Безопасный доступ к агрегированным объектам через weak_ptr::lock()
        [[nodiscard]] std::shared_ptr<Client> LockClient() const noexcept
        {
            return m_client.lock();
        }

        [[nodiscard]] std::shared_ptr<BaseVehicle> LockVehicle() const noexcept
        {
            return m_vehicle.lock();
        }

        // Геттеры атрибутов договора
        [[nodiscard]] std::uint64_t GetId() const noexcept
        {
            return m_contractId;
        }

        [[nodiscard]] std::uint64_t GetClientId() const noexcept
        {
            return m_clientId;
        }

        [[nodiscard]] std::string_view GetClientName() const noexcept
        {
            return m_clientNameSnapshot;
        }

        [[nodiscard]] int GetVehicleInventoryNumber() const noexcept
        {
            return m_vehicleInventoryNumber;
        }

        [[nodiscard]] std::string_view GetVehicleModel() const noexcept
        {
            return m_vehicleModelSnapshot;
        }

        [[nodiscard]] Money GetDailyRate() const noexcept
        {
            return m_dailyRate;
        }

        [[nodiscard]] std::uint32_t GetPlannedDays() const noexcept
        {
            return m_plannedDays;
        }

        [[nodiscard]] std::uint32_t GetActualDays() const noexcept
        {
            return m_actualDays;
        }

        [[nodiscard]] std::uint32_t GetOverdueDays() const noexcept
        {
            return m_overdueDays;
        }

        [[nodiscard]] Money GetBaseCost() const noexcept
        {
            return m_baseCost;
        }

        [[nodiscard]] Money GetPenaltyCost() const noexcept
        {
            return m_penaltyCost;
        }

        [[nodiscard]] Money GetTotalCost() const noexcept
        {
            return m_totalCost;
        }

        [[nodiscard]] ContractState GetState() const noexcept
        {
            return m_state;
        }

        [[nodiscard]] bool IsActive() const noexcept
        {
            return m_state == ContractState::eActive;
        }

        [[nodiscard]] std::string GetPricingPolicyName() const;

        // Формирует подробное текстовое описание договора
        [[nodiscard]] std::string Describe() const;
    };

    // Оператор вывода договора аренды в поток
    std::ostream& operator<<(std::ostream& out, const RentalContract& contract);

} // namespace rental