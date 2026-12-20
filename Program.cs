using System.Text;
using Rental;

// Поддержка кириллицы при вводе и выводе в консоли Windows
Console.InputEncoding = Encoding.UTF8;
Console.OutputEncoding = Encoding.UTF8;

try
{
    var system = new FleetSystem();
    system.SeedDemoData();

    var ui = new ConsoleUI(system);
    ui.Run();
}
catch (Exception ex)
{
    Console.Error.WriteLine($"[КРИТИЧЕСКАЯ ОШИБКА] {ex.Message}");
    Environment.ExitCode = 1;
}