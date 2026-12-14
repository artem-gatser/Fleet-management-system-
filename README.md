# Fleet management system
# Проект: Система управления автопарком
## Разработчик
Гацер А. С.
## Сборка и запуск (C++)
g++ -std=c++20 -Wall -Wextra main.cpp BaseVehicle.cpp maintenance_record.cpp rental_contract.cpp car.cpp truck.cpp FleetAlgorithms.cpp FleetContainers.cpp GenericLambdaDemo.cpp LambdaAlgorithms.cpp LambdaCapture.cpp PaymentVariant.cpp RentalPricingPolicy.cpp -o app
./app

## Сборка и запуск (C#)
dotnet build Fleet-management-system-
dotnet run --project Fleet-management-system-