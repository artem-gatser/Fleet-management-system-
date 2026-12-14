using System.Globalization;

namespace RentalFleet;

// Денежная сумма в рублях с точностью до копеек через decimal
public readonly record struct Money(decimal Amount) : IComparable<Money>
{
    public static Money Zero => new(0m);

    public static Money operator +(Money left, Money right) => new(left.Amount + right.Amount);
    public static Money operator -(Money left, Money right) => new(left.Amount - right.Amount);
    public static Money operator *(Money money, int factor) => new(money.Amount * factor);
    public static Money operator *(int factor, Money money) => new(money.Amount * factor);

    public int CompareTo(Money other) => Amount.CompareTo(other.Amount);

    public override string ToString() =>
        $"{Amount.ToString("0.00", new CultureInfo("ru-RU"))} руб.";
}

public enum VehicleCategory
{
    Passenger,
    Cargo
}

// Базовый класс транспортного средства в автопарке
public abstract class BaseVehicle
{
    public ulong InventoryId { get; }
    public string Model { get; }
    public double BatteryOrFuelPercent { get; }
    public double MileageKm { get; }

    protected BaseVehicle(ulong inventoryId, string model, double batteryOrFuelPercent, double mileageKm)
    {
        InventoryId = inventoryId;
        Model = model;
        BatteryOrFuelPercent = batteryOrFuelPercent;
        MileageKm = mileageKm;
        Console.WriteLine($"[транспорт] Создан объект #{InventoryId}, модель: {Model}");
    }

    public abstract string DescribeDetails();

    public override string ToString() =>
        $"Транспорт #{InventoryId} ({Model}), пробег: {MileageKm:F2} км, заряд/топливо: {BatteryOrFuelPercent:F1}%, {DescribeDetails()}";
}

// Легковой автомобиль
public sealed class Car : BaseVehicle
{
    public int Seats { get; }

    public Car(ulong inventoryId, string model, double batteryOrFuelPercent, double mileageKm, int seats)
        : base(inventoryId, model, batteryOrFuelPercent, mileageKm)
    {
        Seats = seats;
        Console.WriteLine($"[Car] Вызван конструктор для инвентарного номера #{InventoryId}");
    }

    public override string DescribeDetails() => $"мест: {Seats}";
}

// Грузовой автомобиль
public sealed class Truck : BaseVehicle
{
    public double PayloadTons { get; }

    public Truck(ulong inventoryId, string model, double batteryOrFuelPercent, double mileageKm, double payloadTons)
        : base(inventoryId, model, batteryOrFuelPercent, mileageKm)
    {
        PayloadTons = payloadTons;
        Console.WriteLine($"[Truck] Вызван конструктор для инвентарного номера #{InventoryId}");
    }

    public override string DescribeDetails() => $"грузоподъёмность: {PayloadTons:F1} т";
}

// Запись об аренде для демонстрации LINQ и лямбда-выражений
public sealed record RentalRecord(
    string ClientName,
    string VehicleModel,
    int RentalHours,
    Money Penalty,
    bool Completed);

// Алгебраический тип оплаты (аналог std::variant) через abstract record и наследников
public abstract record PaymentMethod;

public sealed record CashPayment(Money Amount) : PaymentMethod;

public sealed record CardPayment(Money Amount, string CardLastFour) : PaymentMethod;

public sealed record PromoWriteOff(string Reason) : PaymentMethod;