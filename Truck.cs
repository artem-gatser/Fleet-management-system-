namespace Rental;

// Грузовой автомобиль (Правило 1: требуется стаж вождения >= 3 лет)
public sealed class Truck : BaseVehicle
{
    public const uint RequiredExperienceYears = 3;

    public double LoadCapacityTons { get; }
    public override string Kind => "Грузовой";

    public Truck(string model, double mileageKm, Money dailyRate, double loadCapacityTons, double? lastMaintenanceMileageKm = null)
        : base(model, mileageKm, dailyRate, lastMaintenanceMileageKm)
    {
        if (loadCapacityTons <= 0.0)
            throw new ArgumentException("Грузоподъёмность должна быть положительной.", nameof(loadCapacityTons));

        LoadCapacityTons = loadCapacityTons;
    }

    private Truck(Truck other) : base(other)
    {
        LoadCapacityTons = other.LoadCapacityTons;
    }

    public override BaseVehicle Clone() => new Truck(this);

    protected override void ValidateSpecificRentRules(Client client)
    {
        if (client.DriverExperienceYears < RequiredExperienceYears)
            throw new InsufficientExperienceException(client.FullName, client.DriverExperienceYears, RequiredExperienceYears);
    }

    public override Money CalculateServiceCost() => new(6000 + (long)Math.Round(LoadCapacityTons * 300.0));

    public override string Describe() => $"{base.Describe()} | грузоподъёмность: {LoadCapacityTons:F1} т";
}