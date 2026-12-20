namespace Rental;

// Клиент пункта проката
public sealed class Client : IEquatable<Client>
{
    private const uint MinDriverAge = 18;

    public ulong Id { get; }
    public string FullName { get; }
    public uint Age { get; }
    public uint DriverExperienceYears { get; }

    public Client(ulong id, string fullName, uint age, uint driverExperienceYears)
    {
        if (id == 0)
            throw new ArgumentException("ID клиента должен быть больше нуля.", nameof(id));
        if (string.IsNullOrWhiteSpace(fullName))
            throw new ArgumentException("ФИО клиента не может быть пустым.", nameof(fullName));
        if (age < MinDriverAge)
            throw new ArgumentException($"Возраст клиента должен быть не меньше {MinDriverAge} лет.", nameof(age));
        if (driverExperienceYears > age - MinDriverAge)
            throw new ArgumentException("Водительский стаж не может превышать (возраст - 18).", nameof(driverExperienceYears));

        Id = id;
        FullName = fullName.Trim();
        Age = age;
        DriverExperienceYears = driverExperienceYears;
    }

    public bool Equals(Client? other) => other is not null && Id == other.Id;
    public override bool Equals(object? obj) => Equals(obj as Client);
    public override int GetHashCode() => Id.GetHashCode();

    public override string ToString() =>
        $"Клиент №{Id}: {FullName} (возраст: {Age}, стаж: {DriverExperienceYears} лет)";
}