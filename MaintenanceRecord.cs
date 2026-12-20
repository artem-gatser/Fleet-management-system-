namespace Rental;

// Запись о техническом обслуживании (композиция внутри BaseVehicle)
public sealed class MaintenanceRecord
{
    public ulong Id { get; }
    public string Description { get; }
    public Money Cost { get; }
    public string Date { get; }

    public MaintenanceRecord(ulong id, string description, Money cost, string date)
    {
        if (id == 0)
            throw new ArgumentException("ID записи ТО должен быть больше нуля.", nameof(id));
        if (string.IsNullOrWhiteSpace(description))
            throw new ArgumentException("Описание работ ТО не может быть пустым.", nameof(description));
        if (cost < new Money(0))
            throw new ArgumentException("Стоимость ТО не может быть отрицательной.", nameof(cost));
        if (string.IsNullOrWhiteSpace(date))
            throw new ArgumentException("Дата ТО не может быть пустой.", nameof(date));

        Id = id;
        Description = description.Trim();
        Cost = cost;
        Date = date.Trim();
    }

    public MaintenanceRecord(MaintenanceRecord other)
        : this(other.Id, other.Description, other.Cost, other.Date)
    { }

    public override string ToString() =>
        $"ТО №{Id} [{Date}]: {Description} — {Cost}";
}