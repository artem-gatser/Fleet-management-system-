using System;

namespace Rental
{
    // Второй наследник: грузовик, запрещаем дальнейшее наследование через sealed
    public sealed class Truck : BaseVehicle, IRentable
    {
        private bool _isRented;

        public double LoadCapacityTons { get; }

        public bool IsAvailableForRent => !_isRented && CanBeRented();

        public Truck(ulong id, string model, double batteryLevel, double mileage, double loadCapacityTons)
            : base(id, model, batteryLevel, mileage)
        {
            LoadCapacityTons = loadCapacityTons;
            Console.WriteLine($"[truck] Создан грузовик id: {Id}, грузоподъемность: {LoadCapacityTons} т");
        }

        public override bool CanBeRented() => BatteryLevel >= 20.0 && LoadCapacityTons > 0.0;

        public void RentTo(string renterName, uint driverExperienceYears)
        {
            if (string.IsNullOrWhiteSpace(renterName))
                throw new RentalException("Имя клиента не может быть пустым.");

            if (driverExperienceYears < 3)
                throw new RentalException($"Недостаточный стаж ({driverExperienceYears} лет), нужно минимум 3 года.");

            if (!IsAvailableForRent)
                throw new RentalException($"Грузовик {Model} недоступен для аренды (занят или низкий заряд/грузоподъёмность).");

            _isRented = true;
            Console.WriteLine($"[truck] Выдан грузовик {Model} клиенту {renterName}.");
        }

        public void ReturnFromRent()
        {
            _isRented = false;
            Console.WriteLine($"[truck] Грузовик {Model} возвращён из аренды.");
        }

        public sealed override string ToString()
        {
            return $"{base.ToString()}, Грузоподъемность: {LoadCapacityTons} т";
        }
    }
}