using System.Runtime.InteropServices;

namespace Rental;

// Тип тарифной политики, выбираемый при оформлении договора аренды
public enum PricingPolicyKind
{
    Standard = 0,
    Discount = 1,
    LongTerm = 2
}

// Алгебраический тип исхода приёмочного осмотра
public abstract record ReturnOutcome(
    ulong ContractId,
    int VehicleInventoryNumber,
    uint OverdueDays,
    Money PenaltyCost,
    Money TotalCost);

public sealed record ReturnedAvailableOutcome(
    ulong ContractId,
    int VehicleInventoryNumber,
    uint OverdueDays,
    Money PenaltyCost,
    Money TotalCost)
    : ReturnOutcome(ContractId, VehicleInventoryNumber, OverdueDays, PenaltyCost, TotalCost);

public sealed record SentToMaintenanceOutcome(
    ulong ContractId,
    int VehicleInventoryNumber,
    uint OverdueDays,
    Money PenaltyCost,
    Money TotalCost,
    ulong MaintenanceRecordId,
    Money MaintenanceCost)
    : ReturnOutcome(ContractId, VehicleInventoryNumber, OverdueDays, PenaltyCost, TotalCost);

// Сводная статистика по автопарку, договорам и финансам
public sealed class FleetStatistics
{
    public int TotalVehicles { get; init; }
    public int AvailableVehicles { get; init; }
    public int RentedVehicles { get; init; }
    public int InMaintenanceVehicles { get; init; }
    public double AvailabilityPercent { get; init; }

    public int TotalClients { get; init; }
    public int TotalContracts { get; init; }
    public int ActiveContracts { get; init; }
    public int CompletedContracts { get; init; }

    public Money TotalRevenue { get; init; }
    public Money TotalPenalties { get; init; }
    public Money TotalMaintenanceCost { get; init; }

    // Упорядоченный словарь по типам ТС
    public SortedDictionary<string, int> VehiclesByKind { get; init; } = new();
}

// Паттерн «Фасад»: центральный координатор системы управления автопарком
public sealed class FleetSystem
{
    private const uint DiscountPolicyPercent = 20;
    private const uint LongTermMinDays = 5;
    private const uint LongTermPayPercent = 85;
    private const long LongTermFixedFineRub = 2000;
    private const double BatteryDegradationPer1000Km = 0.2;

    // Справочные базовые суточные ставки по категориям
    private static readonly Money[] DefaultDailyRates =
    [
        new Money(3500), // Легковой
        new Money(6000), // Грузовой
        new Money(4500)  // Электромобиль
    ];

    private readonly RentalCatalog<BaseVehicle> _fleet = new("Основной автопарк");
    private readonly List<Client> _clients = new();
    private readonly List<RentalContract> _contracts = new();

    private ulong _nextClientId = 1;
    private ulong _nextContractId = 1;
    private ulong _nextMaintenanceRecordId = 1;

    public static ReadOnlySpan<Money> GetDefaultDailyRates() => DefaultDailyRates;

    public IReadOnlyList<BaseVehicle> AllVehicles => _fleet.Items;
    public IReadOnlyList<Client> AllClients => _clients;
    public IReadOnlyList<RentalContract> AllContracts => _contracts;

    // Подсчёт суммы денежных значений по срезу без выделения памяти
    public static Money SumAmounts(ReadOnlySpan<Money> amounts)
    {
        Money total = new(0);
        foreach (Money amount in amounts)
        {
            total += amount;
        }
        return total;
    }

    private static IRentalPricingPolicy CreatePricingPolicy(PricingPolicyKind kind) => kind switch
    {
        PricingPolicyKind.Standard => new StandardPricingPolicy(),
        PricingPolicyKind.Discount => new DiscountPricingPolicy(DiscountPolicyPercent),
        PricingPolicyKind.LongTerm => new CustomPricingPolicy(
            "Долгосрочный (-15% от 5 сут., штраф 2000 руб./сут.)",
            (dailyRate, plannedDays) =>
            {
                Money raw = dailyRate * plannedDays;
                return plannedDays >= LongTermMinDays ? raw.ScaleByPercent(LongTermPayPercent) : raw;
            },
            (_, overdueDays) => new Money(LongTermFixedFineRub) * overdueDays),
        _ => throw new ArgumentOutOfRangeException(nameof(kind), "Неизвестный тип тарифной политики.")
    };

    // Наполнение системы стартовым набором данных
    public void SeedDemoData()
    {
        // Демонстрация обобщённого метода TakeAllFrom<U>
        var incomingCars = new RentalCatalog<Car>("Поступившие легковые авто");
        incomingCars.Add(new Car("Toyota Camry", 18500.0, DefaultDailyRates[0], 5));
        incomingCars.Add(new Car("Skoda Octavia", 42000.0, new Money(2900), 5));
        _fleet.TakeAllFrom(incomingCars);

        RegisterTruck("Volvo FH16", 65000.0, DefaultDailyRates[1], 18.5);
        RegisterTruck("GAZelle Next", 31200.0, new Money(4200), 3.5);

        RegisterElectricCar("Hyundai Ioniq 5", 9400.0, DefaultDailyRates[2], 82.0, 96.5);
        RegisterElectricCar("Tesla Model 3", 21500.0, new Money(5200), 15.0, 94.0);

        RegisterClient("Иван Петров", 31, 7);
        RegisterClient("Алексей Смирнов", 20, 1);
        RegisterClient("Елена Соколова", 28, 5);
    }

    public int RegisterCar(string model, double mileageKm, Money dailyRate, int passengerCapacity)
    {
        var car = new Car(model, mileageKm, dailyRate, passengerCapacity);
        _fleet.Add(car);
        return car.InventoryNumber;
    }

    public int RegisterTruck(string model, double mileageKm, Money dailyRate, double loadCapacityTons)
    {
        var truck = new Truck(model, mileageKm, dailyRate, loadCapacityTons);
        _fleet.Add(truck);
        return truck.InventoryNumber;
    }

    public int RegisterElectricCar(
        string model,
        double mileageKm,
        Money dailyRate,
        double batteryLevelPercent,
        double batteryHealthPercent = 100.0)
    {
        var ev = new ElectricCar(model, mileageKm, dailyRate, batteryLevelPercent, batteryHealthPercent);
        _fleet.Add(ev);
        return ev.InventoryNumber;
    }

    // Клонирование существующего ТС через паттерн «Прототип»
    public int CloneVehicleToFleet(int sourceInventoryNumber)
    {
        BaseVehicle source = FindVehicleByNumber(sourceInventoryNumber)
            ?? throw new EntityNotFoundException($"ТС №{sourceInventoryNumber}");

        BaseVehicle cloned = source.Clone();
        _fleet.Add(cloned);
        return cloned.InventoryNumber;
    }

    public ulong RegisterClient(string fullName, uint age, uint driverExperienceYears)
    {
        ulong newId = _nextClientId;
        var client = new Client(newId, fullName, age, driverExperienceYears);
        _clients.Add(client);
        _nextClientId++;
        return newId;
    }

    // Оформление договора аренды со строгой проверкой правил 1–4
    public ulong CreateRental(
        ulong clientId,
        int vehicleInventoryNumber,
        uint plannedDays,
        PricingPolicyKind policyKind = PricingPolicyKind.Standard)
    {
        Client client = FindClientById(clientId)
            ?? throw new EntityNotFoundException($"клиент №{clientId}");

        BaseVehicle vehicle = FindVehicleByNumber(vehicleInventoryNumber)
            ?? throw new EntityNotFoundException($"ТС №{vehicleInventoryNumber}");

        ulong contractId = _nextContractId;
        var contract = new RentalContract(contractId, client, vehicle, plannedDays, CreatePricingPolicy(policyKind));

        // Переводим ТС в статус «В аренде»; при нарушении правил 1–4 бросится исключение, договор не сохранится
        vehicle.RentTo(client);

        _contracts.Add(contract);
        _nextContractId++;
        return contractId;
    }

    // Приём возврата ТС: осмотр, пробег, деградация батареи, штраф (правило 5), авто-ТО (правило 4)
    public ReturnOutcome ReturnVehicle(
        ulong contractId,
        uint actualDays,
        double addedMileageKm,
        string inspectionDate,
        double? updatedBatteryPercent = null)
    {
        RentalContract contract = FindContractById(contractId)
            ?? throw new EntityNotFoundException($"договор №{contractId}");

        if (!contract.IsActive)
            throw new ContractImmutableException(contractId);
        if (actualDays == 0)
            throw new ArgumentException("Фактический срок аренды должен быть больше нуля.", nameof(actualDays));
        if (addedMileageKm < 0.0)
            throw new ArgumentException("Добавленный пробег не может быть отрицательным.", nameof(addedMileageKm));
        if (string.IsNullOrWhiteSpace(inspectionDate))
            throw new ArgumentException("Дата осмотра не может быть пустой.", nameof(inspectionDate));

        BaseVehicle vehicle = contract.Vehicle;

        if (vehicle is ElectricCar && updatedBatteryPercent is double battery)
        {
            if (battery < 0.0 || battery > 100.0)
                throw new ArgumentException("Уровень заряда должен быть в диапазоне [0, 100].", nameof(updatedBatteryPercent));
        }

        // Шаг 1: В аренде -> На осмотре
        vehicle.BeginReturnInspection();

        // Шаг 2: обновление заряда и деградации батареи для электромобиля
        if (vehicle is ElectricCar electricCar)
        {
            if (updatedBatteryPercent.HasValue)
            {
                electricCar.SetBatteryLevel(updatedBatteryPercent.Value);
            }

            if (addedMileageKm > 0.0)
            {
                double degradation = (addedMileageKm / 1000.0) * BatteryDegradationPer1000Km;
                electricCar.ApplyBatteryDegradation(degradation);
            }
        }

        // Шаг 3: завершение осмотра и возможная авто-отправка на ТО (> 10 000 км)
        ulong candidateMaintenanceId = _nextMaintenanceRecordId;
        bool sentToMaintenance = vehicle.CompleteReturnInspection(addedMileageKm, candidateMaintenanceId, inspectionDate);

        if (sentToMaintenance)
        {
            _nextMaintenanceRecordId++;
        }

        // Шаг 4: закрытие договора и расчёт итоговой суммы со штрафом
        Money totalCost = contract.Complete(actualDays);

        return sentToMaintenance
            ? new SentToMaintenanceOutcome(
                contract.Id,
                vehicle.InventoryNumber,
                contract.OverdueDays,
                contract.PenaltyCost,
                totalCost,
                candidateMaintenanceId,
                vehicle.CalculateServiceCost())
            : new ReturnedAvailableOutcome(
                contract.Id,
                vehicle.InventoryNumber,
                contract.OverdueDays,
                contract.PenaltyCost,
                totalCost);
    }

    public void ChangeContractPricingPolicy(ulong contractId, PricingPolicyKind newPolicyKind)
    {
        RentalContract contract = FindContractById(contractId)
            ?? throw new EntityNotFoundException($"договор №{contractId}");

        contract.SetPricingPolicy(CreatePricingPolicy(newPolicyKind));
    }

    public ulong SendVehicleToMaintenance(int inventoryNumber, string workDescription, Money cost, string date)
    {
        BaseVehicle vehicle = FindVehicleByNumber(inventoryNumber)
            ?? throw new EntityNotFoundException($"ТС №{inventoryNumber}");

        ulong recordId = _nextMaintenanceRecordId;
        vehicle.SendToMaintenance(recordId, workDescription, cost, date);
        _nextMaintenanceRecordId++;
        return recordId;
    }

    public void CompleteVehicleMaintenance(int inventoryNumber)
    {
        BaseVehicle vehicle = FindVehicleByNumber(inventoryNumber)
            ?? throw new EntityNotFoundException($"ТС №{inventoryNumber}");

        vehicle.CompleteMaintenance();
    }

    public void RechargeElectricCar(int inventoryNumber)
    {
        BaseVehicle vehicle = FindVehicleByNumber(inventoryNumber)
            ?? throw new EntityNotFoundException($"ТС №{inventoryNumber}");

        if (vehicle is not ElectricCar electricCar)
            throw new RentalDomainException($"ТС №{inventoryNumber} не является электромобилем и не может быть заряжено.");

        electricCar.RechargeToFull();
    }

    public BaseVehicle? FindVehicleByNumber(int inventoryNumber) =>
        FleetSearch.FindVehicle(_fleet.Items, inventoryNumber);

    public BaseVehicle? FindVehicleByModel(string model) =>
        FleetSearch.FindVehicle(_fleet.Items, model);

    public Client? FindClientById(ulong clientId) =>
        _clients.FirstOrDefault(c => c.Id == clientId);

    public RentalContract? FindContractById(ulong contractId) =>
        _contracts.FirstOrDefault(c => c.Id == contractId);

    public List<BaseVehicle> GetAvailableVehicles() =>
        _fleet.Items.Where(v => v.IsAvailableForRent).ToList();

    public List<BaseVehicle> GetVehiclesSortedByDailyRate() =>
        _fleet.Items
            .OrderBy(v => v.DailyRate)
            .ThenBy(v => v.InventoryNumber)
            .ToList();

    public FleetStatistics GetStatistics()
    {
        int totalVehicles = _fleet.Count;
        int availableVehicles = _fleet.CountAvailable();
        int rentedVehicles = _fleet.Items.Count(v => v.Status == VehicleStatus.Rented);
        int inMaintenanceVehicles = _fleet.Items.Count(v => v.Status == VehicleStatus.InMaintenance);

        double availabilityPercent = totalVehicles > 0
            ? FleetMetrics.Percent(availableVehicles, totalVehicles)
            : 0.0;

        var vehiclesByKind = new SortedDictionary<string, int>();
        var maintenanceCosts = new List<Money>();

        foreach (BaseVehicle vehicle in _fleet.Items)
        {
            vehiclesByKind[vehicle.Kind] = vehiclesByKind.GetValueOrDefault(vehicle.Kind) + 1;
            foreach (MaintenanceRecord record in vehicle.MaintenanceHistory)
            {
                maintenanceCosts.Add(record.Cost);
            }
        }

        var completedRevenues = new List<Money>();
        var penaltyAmounts = new List<Money>();
        int activeContracts = 0;
        int completedContracts = 0;

        foreach (RentalContract contract in _contracts)
        {
            if (contract.IsActive)
            {
                activeContracts++;
            }
            else
            {
                completedContracts++;
                completedRevenues.Add(contract.TotalCost);
                penaltyAmounts.Add(contract.PenaltyCost);
            }
        }

        return new FleetStatistics
        {
            TotalVehicles = totalVehicles,
            AvailableVehicles = availableVehicles,
            RentedVehicles = rentedVehicles,
            InMaintenanceVehicles = inMaintenanceVehicles,
            AvailabilityPercent = availabilityPercent,
            TotalClients = _clients.Count,
            TotalContracts = _contracts.Count,
            ActiveContracts = activeContracts,
            CompletedContracts = completedContracts,
            TotalRevenue = SumAmounts(CollectionsMarshal.AsSpan(completedRevenues)),
            TotalPenalties = SumAmounts(CollectionsMarshal.AsSpan(penaltyAmounts)),
            TotalMaintenanceCost = SumAmounts(CollectionsMarshal.AsSpan(maintenanceCosts)),
            VehiclesByKind = vehiclesByKind
        };
    }

    public static string FormatReturnOutcome(ReturnOutcome outcome) => outcome switch
    {
        ReturnedAvailableOutcome r =>
            $"Договор №{r.ContractId} завершён. ТС №{r.VehicleInventoryNumber} прошло осмотр -> Доступно | просрочка: {r.OverdueDays} дн. | штраф: {r.PenaltyCost} | итого: {r.TotalCost}",
        SentToMaintenanceOutcome s =>
            $"Договор №{s.ContractId} завершён. ТС №{s.VehicleInventoryNumber} превысило 10 000 км -> На ТО (Запись №{s.MaintenanceRecordId}, стоимость ТО: {s.MaintenanceCost}) | просрочка: {s.OverdueDays} дн. | штраф: {s.PenaltyCost} | итого: {s.TotalCost}",
        _ => throw new ArgumentOutOfRangeException(nameof(outcome), "Неизвестный исход возврата.")
    };
}