#include "BaseVehicle.hpp"
#include "FleetMetrics.hpp"
#include "FindVehicle.hpp"
#include "IRentable.hpp"
#include "Money.hpp"
#include "RentalCatalog.hpp"
#include "car.hpp"
#include "truck.hpp"

#include <iomanip>
#include <iostream>
#include <memory>
#include <string>

int main()
{
    using rental::BaseVehicle;
    using rental::CalculatePercent;
    using rental::Car;
    using rental::FindVehicle;
    using rental::IRentable;
    using rental::Money;
    using rental::RentalCatalog;
    using rental::Truck;
    using rental::VehicleFleet;

    std::cout << std::boolalpha;

    // Перегрузка функций поиска (по модели и по инвентарному номеру)
    std::cout << "Function Overloading (FindVehicle)\n";
    VehicleFleet fleet;
    fleet.push_back(std::make_unique<Car>(701, "Toyota Camry", 90.0, 15000.0, 5));
    fleet.push_back(std::make_unique<Truck>(702, "Volvo FH16 Electric", 85.0, 40000.0, 18.5));

    const int secondInventoryNumber = fleet.back()->GetInventoryNumber();
    if (const BaseVehicle* foundByModel = FindVehicle(fleet, "Toyota Camry"))
    {
        std::cout << "Found by model: " << foundByModel->Describe() << "\n";
    }
    if (const BaseVehicle* foundByNumber = FindVehicle(fleet, secondInventoryNumber))
    {
        std::cout << "Found by inventory #" << secondInventoryNumber << ": " << foundByNumber->Describe() << "\n";
    }

    // Перегрузка арифметических операторов (+, +=, *, *=) и сравнений (==, !=, <, <=>)
    std::cout << "\nOperator Overloading (Money & BaseVehicle)\n";
    const Money dailyFine{ 150, 0 };   // 150,00 руб.
    const Money deposit{ 500, 50 };    // 500,50 руб.

    Money total = dailyFine * 3 + deposit;
    total += Money{ 0, 75 };
    total *= 2;

    std::cout << "Total after arithmetic: " << total << " (" << total.TotalKopecks() << " kopecks)\n";
    std::cout << "dailyFine < deposit: " << (dailyFine < deposit) << "\n";
    std::cout << "dailyFine == Money{150, 0}: " << (dailyFine == Money{ 150, 0 }) << "\n";
    std::cout << "dailyFine != deposit: " << (dailyFine != deposit) << "\n";

    if (const BaseVehicle* firstVehicle = FindVehicle(fleet, "Toyota Camry");
        const BaseVehicle * secondVehicle = FindVehicle(fleet, secondInventoryNumber))
    {
        std::cout << "firstVehicle < secondVehicle: " << (*firstVehicle < *secondVehicle) << "\n";
        std::cout << "firstVehicle == firstVehicle: " << (*firstVehicle == *firstVehicle) << "\n";
    }

    // Дружественный operator<< для Money и полиморфный operator<< для BaseVehicle
    std::cout << "\nFriend & Polymorphic Stream Output (operator<<)\n";
    for (const auto& vehicle : fleet)
    {
        if (vehicle)
        {
            const BaseVehicle& baseRef = *vehicle;
            std::cout << baseRef << "\n";
        }
    }
    std::cout << "Deposit formatted via friend operator<<: " << deposit << "\n";

    // Шаблонная функция с ограничением концептом NumericValue
    std::cout << "\nFunction Template with Concept (CalculatePercent)\n";
    std::cout << "Share (3 of 12): " << std::fixed << std::setprecision(1)
        << CalculatePercent(3, 12) << "%\n";
    std::cout << "Battery ratio (42.5 of 85.0): "
        << CalculatePercent(42.5, 85.0) << "%\n";

    // Шаблонный класс RentalCatalog<T> с std::derived_from<T, IRentable> и шаблонным методом TakeAllFrom<U>
    std::cout << "\nClass Template with std::derived_from (RentalCatalog)\n";
    RentalCatalog<Car> carCatalog("Passenger Cars");
    carCatalog.Add(std::make_unique<Car>(801, "Hyundai Ioniq 5", 92.0, 12000.0, 5));

    RentalCatalog<Truck> truckCatalog("Cargo Trucks");
    truckCatalog.Add(std::make_unique<Truck>(802, "MAN eTGM", 78.0, 25000.0, 12.0));

    RentalCatalog<IRentable> combinedCatalog("All Rentable Vehicles");
    combinedCatalog.TakeAllFrom(carCatalog);
    combinedCatalog.TakeAllFrom(truckCatalog);

    std::cout << "Car catalog size after TakeAllFrom: " << carCatalog.Size() << "\n";
    std::cout << "Truck catalog size after TakeAllFrom: " << truckCatalog.Size() << "\n";
    std::cout << "Combined catalog size: " << combinedCatalog.Size()
        << ", available: " << combinedCatalog.CountAvailable() << "\n";

    return 0;
}