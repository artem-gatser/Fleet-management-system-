#include "FleetAlgorithms.hpp"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace rental
{
    void RunAlgorithmsDemo(std::vector<std::unique_ptr<BaseVehicle>>& fleet)
    {
        std::vector<RentalRecord> records{
            { "Ivanov", "Toyota Camry", 4, Money{ 0, 0 }, true },
            { "Petrov", "Volvo FH16 Electric", 18, Money{ 1200, 0 }, false },
            { "Sidorova", "Hyundai Ioniq 5", 9, Money{ 350, 0 }, false },
            { "Kozlov", "Volvo FH16 Electric", 2, Money{ 0, 0 }, false }
        };

        // 1. Сортировка транспорта в парке по модели
        std::ranges::sort(fleet, [](const auto& left, const auto& right) {
            return left->GetModel() < right->GetModel();
            });

        std::cout << "Fleet sorted by model\n";
        for (const auto& vehicle : fleet)
        {
            std::cout << *vehicle << "\n";
        }

        // 2. Поиск по условию: первая аренда с ненулевым штрафом
        auto penalizedIt = std::ranges::find_if(records, [](const RentalRecord& rec) {
            return rec.penalty.TotalKopecks() > 0;
            });
        if (penalizedIt != records.end())
        {
            std::cout << "First penalty for client: " << penalizedIt->clientName
                << " (" << penalizedIt->penalty << ")\n";
        }

        // 3. Поиск конкретного значения в векторе моделей/клиентов
        std::vector<std::string> clients{ "Ivanov", "Petrov", "Sidorova", "Kozlov" };
        auto foundClient = std::ranges::find(clients, std::string_view{ "Sidorova" });
        if (foundClient != clients.end())
        {
            std::cout << "Client found in list: " << *foundClient << "\n";
        }

        // 4. Минимум и максимум по длительности аренды
        auto shortest = std::ranges::min_element(records, [](const RentalRecord& a, const RentalRecord& b) {
            return a.rentalHours < b.rentalHours;
            });
        auto longest = std::ranges::max_element(records, [](const RentalRecord& a, const RentalRecord& b) {
            return a.rentalHours < b.rentalHours;
            });
        if (shortest != records.end() && longest != records.end())
        {
            std::cout << "Min hours: " << shortest->rentalHours
                << " (" << shortest->clientName << "), max: "
                << longest->rentalHours << " (" << longest->clientName << ")\n";
        }

        // 5. Копирование всех записей и копирование по условию (активные аренды)
        std::vector<RentalRecord> allCopy;
        std::ranges::copy(records, std::back_inserter(allCopy));

        std::vector<RentalRecord> activeRecords;
        std::ranges::copy_if(records, std::back_inserter(activeRecords), [](const RentalRecord& rec) {
            return !rec.completed;
            });
        std::cout << "Copied total: " << allCopy.size()
            << ", active rentals: " << activeRecords.size() << "\n";

        // 6. Преобразование в новый контейнер: штраф с надбавкой x2
        std::vector<Money> doubledPenalties;
        std::ranges::transform(records, std::back_inserter(doubledPenalties), [](const RentalRecord& rec) {
            return rec.penalty * 2;
            });
        std::cout << "Doubled penalty for 2nd record: " << doubledPenalties[1] << "\n";

        // 7. Проверка наличия хотя бы одного элемента по условию
        bool hasLongRental = std::ranges::any_of(records, [](const RentalRecord& rec) {
            return rec.rentalHours > 15;
            });
        std::cout << "Any rental longer than 15 hours: " << (hasLongRental ? "yes" : "no") << "\n";

        // 8. Ленивые представления: фильтрация и проекция без создания промежуточного вектора
        auto heavyClientNames = records
            | std::views::filter([](const RentalRecord& rec) { return rec.rentalHours >= 9; })
            | std::views::transform([](const RentalRecord& rec) { return rec.clientName; });

        std::cout << "Clients with rental >= 9 h: ";
        for (const auto& name : heavyClientNames)
        {
            std::cout << name << " ";
        }
        std::cout << "\n";

        // 9. Удаление элемента по значению (std::remove + erase / std::erase)
        auto rmValue = std::remove(clients.begin(), clients.end(), std::string{ "Kozlov" });
        clients.erase(rmValue, clients.end());
        std::erase(clients, std::string{ "Ivanov" });

        // 10. Удаление по предикату (std::remove_if + erase / std::erase_if)
        auto rmCompleted = std::remove_if(records.begin(), records.end(), [](const RentalRecord& rec) {
            return rec.completed;
            });
        records.erase(rmCompleted, records.end());
        std::erase_if(records, [](const RentalRecord& rec) {
            return rec.rentalHours < 5;
            });

        std::cout << "Remaining records after removing completed and < 5 h: " << records.size() << "\n";
    }
} // namespace rental