namespace Rental;

// 4 допустимых статуса транспортного средства
public enum VehicleStatus
{
    Available,
    Rented,
    UnderInspection,
    InMaintenance
}

// Абстрактный базовый класс транспортного средства
public abstract class BaseVehicle : IRentable, IComparable<BaseVehicle>, IEquatable<BaseVehicle>
{
    public const double MaintenanceIntervalKm = 10_000.0;

    private static int _lastInventoryNumber;

    // Композиция: история ТО принадлежит конкретному ТС
    private readonly List<MaintenanceRecord> _maintenanceHistory = new();

    public int InventoryNumber { get; }
    public string Model { get; }
    public double MileageKm { get; private set; }
    public double LastMaintenanceMileageKm { get; private set; }
    public Money DailyRate { get; }
    public VehicleStatus Status { get; private set; }

    public double MileageSinceLastMaintenance => Math.Max(0.0, MileageKm - LastMaintenanceMileageKm);
    public bool NeedsMaintenance => MileageSinceLastMaintenance > MaintenanceIntervalKm;
    public IReadOnlyList<MaintenanceRecord> MaintenanceHistory => _maintenanceHistory;

    public abstract string Kind { get; }
    public virtual bool IsAvailableForRent => Status == VehicleStatus.Available && !NeedsMaintenance;

    protected BaseVehicle(string model, double mileageKm, Money dailyRate, double? lastMaintenanceMileageKm = null)
    {
        if (string.IsNullOrWhiteSpace(model))
            throw new ArgumentException("Модель ТС не может быть пустой.", nameof(model));
        if (mileageKm < 0.0)
            throw new ArgumentException("Пробег не может быть отрицательным.", nameof(mileageKm));
        if (dailyRate <= new Money(0))
            throw new ArgumentException("Суточная ставка должна быть положительной.", nameof(dailyRate));

        double lastService = lastMaintenanceMileageKm ?? mileageKm;
        if (lastService < 0.0 || lastService > mileageKm)
            throw new ArgumentException("Пробег последнего ТО должен быть в диапазоне [0, текущий пробег].", nameof(lastMaintenanceMileageKm));

        InventoryNumber = NextInventoryNumber();
        Model = model.Trim();
        MileageKm = mileageKm;
        LastMaintenanceMileageKm = lastService;
        DailyRate = dailyRate;
        Status = NeedsMaintenance ? VehicleStatus.InMaintenance : VehicleStatus.Available;
    }

    // Конструктор копирования (Prototype)
    protected BaseVehicle(BaseVehicle other)
    {
        InventoryNumber = NextInventoryNumber();
        Model = other.Model;
        MileageKm = other.MileageKm;
        LastMaintenanceMileageKm = other.LastMaintenanceMileageKm;
        DailyRate = other.DailyRate;
        Status = other.NeedsMaintenance ? VehicleStatus.InMaintenance : VehicleStatus.Available;

        foreach (var record in other._maintenanceHistory)
        {
            _maintenanceHistory.Add(new MaintenanceRecord(record));
        }
    }

    public static int NextInventoryNumber() => ++_lastInventoryNumber;

    public abstract BaseVehicle Clone();
    public abstract Money CalculateServiceCost();

    // Паттерн Template Method: общие проверки + ValidateSpecificRentRules
    public void ValidateForRent(Client client)
    {
        if (Status != VehicleStatus.Available)
            throw new VehicleUnavailableException(Header(), $"текущий статус — «{FormatStatus(Status)}»");

        if (NeedsMaintenance)
            throw new VehicleUnavailableException(Header(), "превышен межсервисный пробег (10 000 км)");

        ValidateSpecificRentRules(client);
    }

    protected virtual void ValidateSpecificRentRules(Client client) { }

    public void RentTo(Client client)
    {
        ValidateForRent(client);
        Status = VehicleStatus.Rented;
    }

    public void BeginReturnInspection()
    {
        if (Status != VehicleStatus.Rented)
            throw new RentalDomainException($"Нельзя начать осмотр для {Header()}: текущий статус — «{FormatStatus(Status)}».");

        Status = VehicleStatus.UnderInspection;
    }

    // Завершение осмотра: возвращает true, если ТС автоматически отправлено на ТО
    public bool CompleteReturnInspection(double addedMileageKm, ulong maintenanceRecordId, string date)
    {
        if (Status != VehicleStatus.UnderInspection)
            throw new RentalDomainException($"Транспорт {Header()} не находится на осмотре.");
        if (addedMileageKm < 0.0)
            throw new ArgumentException("Добавленный пробег не может быть отрицательным.", nameof(addedMileageKm));

        MileageKm += addedMileageKm;

        if (NeedsMaintenance)
        {
            Money serviceCost = CalculateServiceCost();
            _maintenanceHistory.Add(new MaintenanceRecord(
                maintenanceRecordId,
                "Плановое ТО после превышения межсервисного пробега 10 000 км",
                serviceCost,
                date));
            Status = VehicleStatus.InMaintenance;
            return true;
        }

        Status = VehicleStatus.Available;
        return false;
    }

    public void SendToMaintenance(ulong recordId, string description, Money cost, string date)
    {
        if (Status == VehicleStatus.Rented || Status == VehicleStatus.UnderInspection)
            throw new RentalDomainException($"Нельзя отправить {Header()} на ТО в статусе «{FormatStatus(Status)}».");

        _maintenanceHistory.Add(new MaintenanceRecord(recordId, description, cost, date));
        Status = VehicleStatus.InMaintenance;
    }

    public void CompleteMaintenance()
    {
        if (Status != VehicleStatus.InMaintenance)
            throw new RentalDomainException($"Транспорт {Header()} сейчас не находится на ТО.");

        LastMaintenanceMileageKm = MileageKm;
        Status = VehicleStatus.Available;
    }

    protected string Header() => $"[{Kind} №{InventoryNumber}] {Model}";

    public static string FormatStatus(VehicleStatus status) => status switch
    {
        VehicleStatus.Available => "Доступно",
        VehicleStatus.Rented => "В аренде",
        VehicleStatus.UnderInspection => "На осмотре",
        VehicleStatus.InMaintenance => "На ТО",
        _ => "Неизвестно"
    };

    public virtual string Describe() =>
        $"{Header()} | статус: {FormatStatus(Status)} | ставка: {DailyRate}/сут. | пробег: {MileageKm:F1} км (после ТО: {MileageSinceLastMaintenance:F1} км)";

    public override string ToString() => Describe();

    public int CompareTo(BaseVehicle? other) =>
        other is null ? 1 : InventoryNumber.CompareTo(other.InventoryNumber);

    public bool Equals(BaseVehicle? other) =>
        other is not null && InventoryNumber == other.InventoryNumber;

    public override bool Equals(object? obj) => Equals(obj as BaseVehicle);
    public override int GetHashCode() => InventoryNumber.GetHashCode();
}