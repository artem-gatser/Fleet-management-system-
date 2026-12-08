# Fleet management system
# Проект: Система управления автопарком
## Разработчик
Гацер А. С.
## Сборка и запуск (C++)
g++ -std=c++20 -Wall -Wextra main.cpp vehicle.cpp maintenance_record.cpp rental_contract.cpp car.cpp truck.cpp IRentable.hpp IRentalPricingPolicy.hpp IssueRental.hpp rental_exceptions.hpp TryRentVehicle.hpp -o app
./app

## Сборка и запуск (C#)
dotnet build Fleet-management-system-
dotnet run --project Fleet-management-system-