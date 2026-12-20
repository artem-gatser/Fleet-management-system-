namespace Rental;

// Базовое исключение нарушений правил предметной области
public class RentalDomainException : Exception
{
    public RentalDomainException(string message) : base(message) { }
}

// Правило 1: недостаточный водительский стаж
public sealed class InsufficientExperienceException : RentalDomainException
{
    public InsufficientExperienceException(string clientName, uint actualYears, uint requiredYears)
        : base($"У клиента «{clientName}» недостаточный водительский стаж ({actualYears} лет), требуется минимум {requiredYears} лет.")
    { }
}

// Правило 2: ТС недоступно для аренды (статус != Доступно или требуется ТО)
public sealed class VehicleUnavailableException : RentalDomainException
{
    public VehicleUnavailableException(string vehicleHeader, string reason)
        : base($"Транспорт {vehicleHeader} недоступен для аренды: {reason}.")
    { }
}

// Правило 3: заряд электромобиля ниже допустимого порога (20%)
public sealed class LowBatteryException : RentalDomainException
{
    public LowBatteryException(string vehicleHeader, double batteryPercent, double minPercent)
        : base($"У электромобиля {vehicleHeader} слишком низкий заряд ({batteryPercent:F0}%), требуется минимум {minPercent:F0}%.")
    { }
}

// Правило 6: попытка изменить завершённый договор аренды
public sealed class ContractImmutableException : RentalDomainException
{
    public ContractImmutableException(ulong contractId)
        : base($"Договор №{contractId} уже завершён и не подлежит изменению.")
    { }
}

// Сущность не найдена в реестре
public sealed class EntityNotFoundException : RentalDomainException
{
    public EntityNotFoundException(string entityDescription)
        : base($"Сущность не найдена: {entityDescription}.")
    { }
}