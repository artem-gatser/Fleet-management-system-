namespace Rental;

// Легковой автомобиль
public sealed class Car : BaseVehicle
{
    public int PassengerCapacity { get; }
    public override string Kind => "Легковой";

    public Car(string model, double mileageKm, Money dailyRate, int passengerCapacity, double? lastMaintenanceMileageKm = null)
        : base(model, mileageKm, dailyRate, lastMaintenanceMileageKm)
    {
        if (passengerCapacity < 1 || passengerCapacity > 9)
            throw new ArgumentException("Количество мест должно быть в диапазоне [1, 9].", nameof(passengerCapacity));

        PassengerCapacity = passengerCapacity;
    }

    private Car(Car other) : base(other)
    {
        PassengerCapacity = other.PassengerCapacity;
    }

    public override BaseVehicle Clone() => new Car(this);

    public override Money CalculateServiceCost() => new(3500 + PassengerCapacity * 200);

    public override string Describe() => $"{base.Describe()} | мест: {PassengerCapacity}";
}