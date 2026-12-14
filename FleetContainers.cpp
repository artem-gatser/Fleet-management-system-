#include "FleetContainers.hpp"

#include <iostream>
#include <utility>

#include "Car.hpp"
#include "Truck.hpp"

namespace rental
{
    void RunContainersDemo(std::vector<std::unique_ptr<BaseVehicle>>& fleet)
    {
        // std::vector с умными указателями на базовый класс
        fleet.push_back(std::make_unique<Car>(101ULL, "Toyota Camry", 92.0, 18500.0, 4));
        fleet.push_back(std::make_unique<Truck>(102ULL, "Volvo FH16 Electric", 85.0, 12400.0, 18.5));
        fleet.push_back(std::make_unique<Car>(103ULL, "Hyundai Ioniq 5", 78.0, 9300.0, 5));

        std::cout << "Fleet (std::vector<std::unique_ptr<BaseVehicle>>)\n";
        for (const auto& vehicle : fleet)
        {
            std::cout << *vehicle << "\n";
        }

        // std::array — тарифы по категориям
        std::cout << "Cargo rate: " << HourlyRateFor(VehicleCategory::eCargo) << "\n";

        // std::list — очередь ожидания (вставка/удаление без сдвига остальных элементов)
        std::list<std::string> reservationQueue{ "Ivanov", "Petrov", "Sidorova" };
        reservationQueue.push_back("Smirnov");
        auto it = reservationQueue.begin();
        if (it != reservationQueue.end())
        {
            ++it; // переход ко второму элементу ("Petrov")
            reservationQueue.erase(it);
        }

        // std::map — задолженности клиентов (упорядочены по ключу)
        std::map<std::string, Money> clientDebts{
            { "Petrov", Money{ 1200, 0 } },
            { "Ivanov", Money{ 350, 0 } }
        };
        clientDebts["Sidorova"] += Money{ 500, 0 };

        std::cout << "Debts (std::map)\n";
        for (const auto& [client, debt] : clientDebts)
        {
            std::cout << client << ": " << debt << "\n";
        }

        // std::span — подсчёт суммы для всего массива, всего вектора и его части
        std::vector<Money> invoices{
            Money{ 1500, 0 },
            Money{ 2300, 50 },
            Money{ 900, 0 }
        };

        std::cout << "Sum of all rates (std::array): " << SumAmounts(kHourlyRates) << "\n";
        std::cout << "Sum of all invoices (std::vector): " << SumAmounts(invoices) << "\n";
        std::cout << "Sum of first two invoices (std::span): "
            << SumAmounts(std::span{ invoices }.first(2)) << "\n";
    }
} // namespace rental