# Система управления автопарком (Fleet Management System)

## Разработчик
Гацер А. С., группа ПИ-53

## Сборка и запуск (C++20)

```bash
g++ -std=c++20 -Wall -Wextra main.cpp base_vehicle.cpp car.cpp truck.cpp electric_car.cpp client.cpp maintenance_record.cpp rental_contract.cpp fleet_system.cpp console_ui.cpp -o app
./app

## Сборка и запуск (C#)
dotnet build Fleet-management-system-
dotnet run --project Fleet-management-system-