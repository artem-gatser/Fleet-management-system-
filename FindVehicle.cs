namespace Rental;

// Перегруженные методы поиска ТС
public static class FleetSearch
{
    public static BaseVehicle? FindVehicle(IEnumerable<BaseVehicle> fleet, string model)
    {
        ArgumentNullException.ThrowIfNull(fleet);
        if (string.IsNullOrWhiteSpace(model))
            return null;

        return fleet.FirstOrDefault(v =>
            v is not null && string.Equals(v.Model, model, StringComparison.OrdinalIgnoreCase));
    }

    public static BaseVehicle? FindVehicle(IEnumerable<BaseVehicle> fleet, int inventoryNumber)
    {
        ArgumentNullException.ThrowIfNull(fleet);
        return fleet.FirstOrDefault(v => v is not null && v.InventoryNumber == inventoryNumber);
    }
}