using System;
using static System.Console;
using GeoCoord = Rental.GeoPoint;
using LogStream = Rental.IssueLog;

namespace Rental
{
    internal static class Program
    {
        // Создаёт временный объект автомобиля внутри метода и возвращает слабую ссылку на него.
        private static WeakReference CreateTemporaryCarWatcher()
        {
            var tempCar = new Car(999, "Списанный седан", 0.0, 300000.0, 4);
            return new WeakReference(tempCar);
        }

        private static void Main(string[] args)
        {
            // Поддержка кириллицы в консоли
            OutputEncoding = System.Text.Encoding.UTF8;

            // Раннее и позднее связывание (new vs override)
            WriteLine("\nРАННЕЕ И ПОЗДНЕЕ СВЯЗЫВАНИЕ");
            var bindingCar = new Car(301, "BMW i4", 90.0, 5000.0, 5);
            BaseVehicle baseRef = bindingCar;
            WriteLine($"Через BaseVehicle (GetBindingMode): {baseRef.GetBindingMode()}");
            WriteLine($"Через Car (GetBindingMode):         {bindingCar.GetBindingMode()}");
            WriteLine($"Через BaseVehicle (DescribeRole):   {baseRef.DescribeRole()}");

            // Проверка типа во время выполнения (is и as)
            WriteLine("\nПРОВЕРКА ТИПА (is / as)");
            if (baseRef is IRentable)
            {
                WriteLine($"Объект {bindingCar.Model} реализует IRentable, доступен: {bindingCar.IsAvailableForRent}");
            }

            IRentable rentableCar = baseRef as IRentable;
            WriteLine($"Результат приведения через as: {(rentableCar != null ? "успешно" : "null")}");

            // Сортировка через стандартный интерфейс IComparable<BaseVehicle>
            WriteLine("\nСОРТИРОВКА ЧЕРЕЗ IComparable");
            BaseVehicle[] fleetForSort =
            {
                new Car(302, "Volkswagen ID.4", 75.0, 14000.0, 5),
                new Car(303, "Audi Q4 e-tron", 80.0, 9000.0, 5),
                bindingCar
            };
            Array.Sort(fleetForSort);
            foreach (var v in fleetForSort)
            {
                WriteLine($"  - {v.Model}");
            }

            // Конфигурирование поведения через интерфейс IRentalPricingPolicy
            WriteLine("\nКОНФИГУРИРОВАНИЕ ПОВЕДЕНИЯ");
            IRentalPricingPolicy policy = new StandardPricingPolicy();
            WriteLine($"[{policy.PolicyName}] 5 дней по 4000: {policy.CalculateCost(4000.0, 5)}");
            policy = new DiscountPricingPolicy();
            WriteLine($"[{policy.PolicyName}] 5 дней по 4000: {policy.CalculateCost(4000.0, 5)}");

            // Исключения и обязательный блок finally
            WriteLine("\nИСКЛЮЧЕНИЯ И FINALLY");
            int attempts = 0;
            try
            {
                if (rentableCar == null)
                {
                    throw new RentalException("Объект не поддерживает интерфейс IRentable.");
                }

                attempts++;
                rentableCar.RentTo("Елена", 5);
                // Повторная выдача уже занятого авто вызовет RentalException
                attempts++;
                rentableCar.RentTo("Максим", 4);
            }
            catch (RentalException ex)
            {
                WriteLine($"Перехвачено исключение: {ex.Message}");
            }
            finally
            {
                WriteLine($"[finally] Проверка завершена. Всего попыток выдачи: {attempts}");
            }

            WriteLine("\nДЕМОНСТРАЦИЯ ЗАВЕРШЕНА");
        }
    }

    // Структура для географических координат автомобиля (значимый тип)
    public struct GeoPoint
    {
        public double Latitude;
        public double Longitude;
    }
}