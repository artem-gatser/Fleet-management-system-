#include "LambdaAlgorithms.hpp"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <ranges>
#include <vector>

namespace rental
{
    void RunLambdaAlgorithmsDemo(std::vector<RentalRecord>& records)
    {
        std::cout << "Lambda functions in algorithms\n";

        // 1. Правило сравнения при сортировке: по длительности аренды (по убыванию)
        std::ranges::sort(records, [](const RentalRecord& lhs, const RentalRecord& rhs) {
            return lhs.rentalHours > rhs.rentalHours;
            });
        std::cout << "After sorting by hours (descending), first client: "
            << records.front().clientName << " (" << records.front().rentalHours << " h)\n";

        // 2. Условие поиска: первая запись с арендой от 8 часов и более
        auto foundLong = std::ranges::find_if(records, [](const RentalRecord& rec) {
            return rec.rentalHours >= 8;
            });
        if (foundLong != records.end())
        {
            std::cout << "Found rental >= 8 h: " << foundLong->clientName
                << " (" << foundLong->vehicleModel << ")\n";
        }

        // 3. Условие фильтрации: выборка невозвращённых аренд через copy_if
        std::vector<RentalRecord> unreturned;
        std::ranges::copy_if(records, std::back_inserter(unreturned), [](const RentalRecord& rec) {
            return !rec.completed;
            });
        std::cout << "Unreturned rentals: " << unreturned.size() << "\n";

        // 4. Преобразование: формирование списка штрафов с надбавкой 500 руб. через transform
        std::vector<Money> adjustedPenalties;
        std::ranges::transform(records, std::back_inserter(adjustedPenalties), [](const RentalRecord& rec) {
            return rec.penalty + Money{ 500, 0 };
            });
        std::cout << "First record penalty after +500 rub.: " << adjustedPenalties.front() << "\n";

        // 5. Условие удаления: удаление записей с нулевым штрафом и завершённых
        std::erase_if(records, [](const RentalRecord& rec) {
            return rec.completed && rec.penalty.TotalKopecks() == 0;
            });
        std::cout << "Remaining records after removing completed without penalty: " << records.size() << "\n";
    }
} // namespace rental