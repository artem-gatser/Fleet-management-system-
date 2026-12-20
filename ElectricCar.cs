namespace Rental;

// Электромобиль (Правило 3: минимальный уровень заряда для выдачи — 20%)
public sealed class ElectricCar : BaseVehicle
{
    public const double MinRentBatteryPercent = 20.0;

    public double BatteryLevelPercent { get; private set; }
    public double BatteryHealthPercent { get; private set; }
    public override string Kind => "Электромобиль";

    public override bool IsAvailableForRent =>
        base.IsAvailableForRent && BatteryLevelPercent >= MinRentBatteryPercent;

    public ElectricCar(
        string model,
        double mileageKm,
        Money dailyRate,
        double batteryLevelPercent,
        double batteryHealthPercent = 100.0,
        double? lastMaintenanceMileageKm = null)
        : base(model, mileageKm, dailyRate, lastMaintenanceMileageKm)
    {
        if (batteryLevelPercent < 0.0 || batteryLevelPercent > 100.0)
            throw new ArgumentException("Уровень заряда должен быть в диапазоне [0, 100].", nameof(batteryLevelPercent));
        if (batteryHealthPercent <= 0.0 || batteryHealthPercent > 100.0)
            throw new ArgumentException("Состояние батареи должно быть в диапазоне (0, 100].", nameof(batteryHealthPercent));

        BatteryLevelPercent = batteryLevelPercent;
        BatteryHealthPercent = batteryHealthPercent;
    }

    private ElectricCar(ElectricCar other) : base(other)
    {
        BatteryLevelPercent = other.BatteryLevelPercent;
        BatteryHealthPercent = other.BatteryHealthPercent;
    }

    public override BaseVehicle Clone() => new ElectricCar(this);

    protected override void ValidateSpecificRentRules(Client client)
    {
        if (BatteryLevelPercent < MinRentBatteryPercent)
            throw new LowBatteryException(Header(), BatteryLevelPercent, MinRentBatteryPercent);
    }

    public void SetBatteryLevel(double percent)
    {
        if (percent < 0.0 || percent > 100.0)
            throw new ArgumentException("Уровень заряда должен быть в диапазоне [0, 100].", nameof(percent));

        BatteryLevelPercent = percent;
    }

    public void RechargeToFull() => BatteryLevelPercent = 100.0;

    public void ApplyBatteryDegradation(double lossPercent)
    {
        if (lossPercent < 0.0)
            throw new ArgumentException("Потеря ёмкости батареи не может быть отрицательной.", nameof(lossPercent));

        BatteryHealthPercent = Math.Max(1.0, BatteryHealthPercent - lossPercent);
    }

    public override Money CalculateServiceCost()
    {
        double wearPercent = 100.0 - BatteryHealthPercent;
        return new Money(4000 + (long)Math.Round(wearPercent * 150.0));
    }

    public override string Describe() =>
        $"{base.Describe()} | заряд: {BatteryLevelPercent:F1}% | батарея: {BatteryHealthPercent:F1}%";
}