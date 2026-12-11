using System;
using System.Collections.Generic;

namespace Rental
{
    internal static class Program
    {
        private static void Main()
        {
            Console.WriteLine("1. Перегрузка FindVehicle");
            var truck1 = new Truck(101UL, "Volvo FH16 Electric", 85.0, 12400.0, 18.5);
            var truck2 = new Truck(102UL, "MAN eTGM", 45.0, 28900.0, 14.0);
            var truck3 = new Truck(103UL, "Scania 25 P", 15.0, 41200.0, 12.0);

            var allVehicles = new List<BaseVehicle> { truck1, truck2, truck3 };

            BaseVehicle? foundByModel = FleetSearch.FindVehicle(allVehicles, "man etgm");
            BaseVehicle? foundById = FleetSearch.FindVehicle(allVehicles, 103UL);

            Console.WriteLine($"Поиск по модели: {foundByModel?.Model ?? "не найдено"}");
            Console.WriteLine($"Поиск по Id (103): {foundById?.Model ?? "не найдено"}");

            Console.WriteLine("\n2. Операторы Money");
            Money baseRate = Money.FromRubles(4500);
            Money extraFee = Money.FromRubles(750, 50);
            Money totalThreeDays = baseRate * 3 + extraFee;
            Money doubledByPrefix = 2 * baseRate;

            Console.WriteLine($"Базовая ставка: {baseRate}");
            Console.WriteLine($"3 дня + доплата: {totalThreeDays}");
            Console.WriteLine($"2 * базовая ставка: {doubledByPrefix}");
            Console.WriteLine($"baseRate == doubledByPrefix: {baseRate == doubledByPrefix}");
            Console.WriteLine($"baseRate != extraFee: {baseRate != extraFee}");
            Console.WriteLine($"Сравнение CompareTo: {baseRate.CompareTo(extraFee)}");

            Console.WriteLine("\n3. Обобщённый метод FleetMetrics.Percent<T>");
            double availablePercent = FleetMetrics.Percent(2, 3);
            double batteryPercent = FleetMetrics.Percent(85.0, 100.0);

            Console.WriteLine($"Доступно техники: {availablePercent:F1}%");
            Console.WriteLine($"Заряд батареи: {batteryPercent:F1}%");

            Console.WriteLine("\n4. Обобщённый класс RentalCatalog<T>");
            var trucksCatalog = new RentalCatalog<Truck>("Грузовики");
            trucksCatalog.Add(truck1);
            trucksCatalog.Add(truck2);
            trucksCatalog.Add(truck3);

            truck1.RentTo("Иван Петров", 5);

            var generalRentableCatalog = new RentalCatalog<IRentable>("Общий каталог аренды");
            generalRentableCatalog.TakeAllFrom(trucksCatalog);

            Console.WriteLine($"Осталось в каталоге '{trucksCatalog.Name}': {trucksCatalog.Count}");
            Console.WriteLine($"Всего в каталоге '{generalRentableCatalog.Name}': {generalRentableCatalog.Count}");
            Console.WriteLine($"Доступно для аренды в общем каталоге: {generalRentableCatalog.CountAvailable()}");

            truck1.ReturnFromRent();
            Console.WriteLine($"Доступно после возврата: {generalRentableCatalog.CountAvailable()}");
        }
    }
}