#include "car.hpp"
#include "truck.hpp"
#include "IssueRental.hpp"
#include "BaseVehicle.hpp"
#include "TryRentVehicle.hpp"
#include "rental_exceptions.hpp"
#include "IRentalPricingPolicy.hpp"
#include <iostream>
#include <memory>

int main()
{
    rental::Car car(701, "Toyota Camry", 90.0, 15000.0, 5);
    rental::Truck truck(702, "Volvo FH16 Electric", 85.0, 40000.0, 18.5);

    // 1. Передаём разные классы через один и тот же интерфейс IRentable&
    rental::IssueRental(car, "Ivan Petrov", 3);
    rental::IssueRental(truck, "Sergey Volkov", 6);

    // 2. Повторная выдача занятого авто покажет, что объект уже недоступен
    rental::IssueRental(car, "Anna Smirnova", 5);

    // 3. Возвращаем через интерфейс и выдаём снова
    rental::CompleteRental(car);
    rental::IssueRental(car, "Anna Smirnova", 5);

    // 4. Работа через указатель на интерфейс
    rental::IRentable* rentablePtr = &truck;
    std::cout << "Truck available now: " << (rentablePtr->IsAvailableForRent() ? "Yes" : "No") << "\n";
    rental::CompleteRental(*rentablePtr);
    std::cout << "Truck available after return: " << (rentablePtr->IsAvailableForRent() ? "Yes" : "No") << "\n";

    // 5. Множественное наследование: Car и Truck наследуют одновременно BaseVehicle (ЛР 4) и IRentable (ЛР 5)
    std::cout << "\nMultiple Inheritance Demonstration\n";
    rental::BaseVehicle& carAsBase = car;       // Доступ к тому же объекту через абстрактный класс BaseVehicle
    rental::IRentable& carAsRentable = car;    // Доступ к тому же объекту через интерфейс IRentable

    // Вызываем методы абстрактного базового класса (Describe, Clone)
    std::cout << "[Via BaseVehicle] " << carAsBase.Describe() << "\n";
    std::unique_ptr<rental::BaseVehicle> clonedCar = carAsBase.Clone();
    std::cout << "[Via BaseVehicle Clone] " << clonedCar->Describe() << "\n";

    // Вызываем методы интерфейса аренды на том же экземпляре Car
    std::cout << "[Via IRentable] Available before rent: "
        << (carAsRentable.IsAvailableForRent() ? "Yes" : "No") << "\n";
    carAsRentable.RentTo("Dmitry Sokolov", 5);
    std::cout << "[Via IRentable] Available after rent: "
        << (carAsRentable.IsAvailableForRent() ? "Yes" : "No") << "\n";
    carAsRentable.ReturnFromRent();

    // Аналогичная проверка множественного наследования для Truck
    rental::BaseVehicle& truckAsBase = truck;
    rental::IRentable& truckAsRentable = truck;
    std::cout << "[Truck via BaseVehicle] " << truckAsBase.Describe() << "\n";
    std::cout << "[Truck via IRentable] Available: "
        << (truckAsRentable.IsAvailableForRent() ? "Yes" : "No") << "\n";

    std::cout << "\nEarly vs Late Binding\n";
    rental::Car demoCar(905, "Audi A4", 80.0, 31000.0, 5);

    rental::BaseVehicle* ptr = &demoCar;
    rental::BaseVehicle& ref = demoCar;

    // Раннее связывание: невиртуальный метод выбирается по типу BaseVehicle* / BaseVehicle&
    std::cout << "[Early binding via BaseVehicle*] Kind: " << ptr->GetKind()
        << ", Model: " << ptr->GetModel() << "\n";
    std::cout << "[Early binding via BaseVehicle&] Kind: " << ref.GetKind()
        << ", Model: " << ref.GetModel() << "\n";

    // Позднее связывание: виртуальный метод выбирается по реальному типу объекта (Car)
    std::cout << "[Late binding via BaseVehicle*] " << ptr->Describe() << "\n";
    std::cout << "[Late binding via BaseVehicle&] " << ref.Describe() << "\n";

    std::cout << "\nRuntime Type Check (dynamic_cast)\n";
    rental::Car rentCar(910, "Kia EV6", 95.0, 8000.0, 5);
    rental::Truck rentTruck(911, "MAN eTGM", 75.0, 29000.0, 12.0);

    // Работаем через ссылку на базовый класс BaseVehicle&
    rental::BaseVehicle& v1 = rentCar;
    rental::BaseVehicle& v2 = rentTruck;

    rental::TryRentVehicle(v1, "Alexey Volkov", 4);
    rental::TryRentVehicle(v2, "Maria Ivanova", 7);

    rental::RentalOrder order("Car #701", 3000.0, std::make_unique<rental::StandardPricing>());
    std::cout << "[" << order.PolicyName() << "] 4 days: " << order.Total(4) << "\n"; // 12000

    // Динамически меняем поведение во время выполнения
    order.SetPolicy(std::make_unique<rental::DiscountPricing>());
    std::cout << "[" << order.PolicyName() << "] 4 days: " << order.Total(4) << "\n"; // 9600

    std::cout << "\n--- Exceptions Demonstration (try / throw / catch) ---\n";
    rental::Car excCar(920, "Hyundai Ioniq 5", 90.0, 11000.0, 5);
    rental::IRentable& excRentable = excCar;

    // 1. Успешная выдача
    try
    {
        rental::IssueRentalOrThrow(excRentable, "Pavel Orlov", 4);
    }
    catch (const rental::InvalidRentalParameterException& ex)
    {
        std::cout << "[Caught InvalidRentalParameterException] " << ex.what() << "\n";
    }
    catch (const rental::VehicleUnavailableException& ex)
    {
        std::cout << "[Caught VehicleUnavailableException] " << ex.what() << "\n";
    }
    catch (const std::exception& ex)
    {
        std::cout << "[Caught std::exception] " << ex.what() << "\n";
    }

    // 2. Попытка выдать уже занятый автомобиль -> VehicleUnavailableException
    try
    {
        rental::IssueRentalOrThrow(excRentable, "Olga Morozova", 6);
    }
    catch (const rental::InvalidRentalParameterException& ex)
    {
        std::cout << "[Caught InvalidRentalParameterException] " << ex.what() << "\n";
    }
    catch (const rental::VehicleUnavailableException& ex)
    {
        std::cout << "[Caught VehicleUnavailableException] " << ex.what() << " -> client added to waitlist\n";
    }
    catch (const std::exception& ex)
    {
        std::cout << "[Caught std::exception] " << ex.what() << "\n";
    }

    // 3. Некорректный параметр (пустое имя) -> InvalidRentalParameterException
    try
    {
        rental::IssueRentalOrThrow(excRentable, "", 3);
    }
    catch (const rental::InvalidRentalParameterException& ex)
    {
        std::cout << "[Caught InvalidRentalParameterException] " << ex.what() << " -> ask user for name\n";
    }
    catch (const rental::VehicleUnavailableException& ex)
    {
        std::cout << "[Caught VehicleUnavailableException] " << ex.what() << "\n";
    }
    catch (const std::exception& ex)
    {
        std::cout << "[Caught std::exception] " << ex.what() << "\n";
    }

    return 0;
}