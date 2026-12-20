#include "console_ui.hpp"
#include "fleet_system.hpp"

#include <exception>
#include <iostream>

int main()
{
    try
    {
        // Инициализация фасада системы и наполнение стартовым набором данных
        rental::FleetSystem system{};
        system.SeedDemoData();

        // Запуск интерактивного консольного интерфейса
        rental::ConsoleUI ui{ system };
        ui.Run();
        return 0;
    }
    catch (const std::exception& ex)
    {
        std::cerr << "[FATAL ERROR] " << ex.what() << "\n";
        return 1;
    }
}