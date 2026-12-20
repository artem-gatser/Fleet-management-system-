namespace Rental;

public enum ContractState
{
    Active,
    Completed
}

// Договор аренды (агрегация Client и BaseVehicle + стратегия IRentalPricingPolicy)
public sealed class RentalContract
{
    public ulong Id { get; }
    public Client Client { get; private set; }
    public BaseVehicle Vehicle { get; private set; }
    public uint PlannedDays { get; }
    public uint ActualDays { get; private set; }
    public uint OverdueDays => ActualDays > PlannedDays ? ActualDays - PlannedDays : 0;

    public IRentalPricingPolicy PricingPolicy { get; private set; }
    public Money BaseCost { get; private set; }
    public Money PenaltyCost { get; private set; }
    public Money TotalCost => BaseCost + PenaltyCost;
    public ContractState State { get; private set; } = ContractState.Active;
    public bool IsActive => State == ContractState.Active;

    public RentalContract(
        ulong id,
        Client client,
        BaseVehicle vehicle,
        uint plannedDays,
        IRentalPricingPolicy pricingPolicy)
    {
        if (id == 0)
            throw new ArgumentException("ID договора должен быть больше нуля.", nameof(id));
        if (plannedDays == 0)
            throw new ArgumentException("Плановый срок аренды должен быть больше нуля.", nameof(plannedDays));

        Id = id;
        Client = client ?? throw new ArgumentNullException(nameof(client));
        Vehicle = vehicle ?? throw new ArgumentNullException(nameof(vehicle));
        PlannedDays = plannedDays;
        PricingPolicy = pricingPolicy ?? throw new ArgumentNullException(nameof(pricingPolicy));

        BaseCost = PricingPolicy.CalculateBaseCost(Vehicle.DailyRate, PlannedDays);
        PenaltyCost = new Money(0);
    }

    public void SetPricingPolicy(IRentalPricingPolicy newPolicy)
    {
        EnsureMutable();
        PricingPolicy = newPolicy ?? throw new ArgumentNullException(nameof(newPolicy));
        BaseCost = PricingPolicy.CalculateBaseCost(Vehicle.DailyRate, PlannedDays);
    }

    public void ReassignClient(Client newClient)
    {
        EnsureMutable();
        Client = newClient ?? throw new ArgumentNullException(nameof(newClient));
    }

    public void ReassignVehicle(BaseVehicle newVehicle)
    {
        EnsureMutable();
        Vehicle = newVehicle ?? throw new ArgumentNullException(nameof(newVehicle));
        BaseCost = PricingPolicy.CalculateBaseCost(Vehicle.DailyRate, PlannedDays);
    }

    public Money Complete(uint actualDays)
    {
        EnsureMutable();
        if (actualDays == 0)
            throw new ArgumentException("Фактический срок аренды должен быть больше нуля.", nameof(actualDays));

        ActualDays = actualDays;
        PenaltyCost = OverdueDays > 0
            ? PricingPolicy.CalculateLatePenalty(Vehicle.DailyRate, OverdueDays)
            : new Money(0);

        State = ContractState.Completed;
        return TotalCost;
    }

    private void EnsureMutable()
    {
        if (!IsActive)
            throw new ContractImmutableException(Id);
    }

    public override string ToString()
    {
        string statusText = IsActive ? "Активен" : "Завершён";
        string details = IsActive
            ? $"план: {PlannedDays} дн. | итого: {TotalCost}"
            : $"план: {PlannedDays} дн., факт: {ActualDays} дн., просрочка: {OverdueDays} дн. | штраф: {PenaltyCost} | итого: {TotalCost}";

        return $"Договор №{Id} [{statusText}] | клиент: {Client.FullName} (№{Client.Id}) | ТС: №{Vehicle.InventoryNumber} {Vehicle.Model} | {details} | тариф: {PricingPolicy.PolicyName}";
    }
}