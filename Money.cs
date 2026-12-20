namespace Rental;

// Значимый тип для денежных сумм: хранит целое число копеек
public readonly struct Money : IEquatable<Money>, IComparable<Money>
{
    public long Kopecks { get; }

    public Money(long rubles, int kopecks = 0)
    {
        Kopecks = rubles * 100 + kopecks;
    }

    private Money(long totalKopecks, bool fromKopecks)
    {
        Kopecks = totalKopecks;
    }

    public static Money FromKopecks(long kopecks) => new(kopecks, true);

    public Money ScaleByPercent(uint percent)
    {
        long scaled = (Kopecks * percent + 50) / 100;
        return FromKopecks(scaled);
    }

    public static Money operator +(Money left, Money right) => FromKopecks(left.Kopecks + right.Kopecks);
    public static Money operator -(Money left, Money right) => FromKopecks(left.Kopecks - right.Kopecks);
    public static Money operator *(Money price, long multiplier) => FromKopecks(price.Kopecks * multiplier);
    public static Money operator *(long multiplier, Money price) => price * multiplier;

    public static bool operator ==(Money left, Money right) => left.Kopecks == right.Kopecks;
    public static bool operator !=(Money left, Money right) => !(left == right);
    public static bool operator <(Money left, Money right) => left.Kopecks < right.Kopecks;
    public static bool operator >(Money left, Money right) => left.Kopecks > right.Kopecks;
    public static bool operator <=(Money left, Money right) => left.Kopecks <= right.Kopecks;
    public static bool operator >=(Money left, Money right) => left.Kopecks >= right.Kopecks;

    public bool Equals(Money other) => Kopecks == other.Kopecks;
    public override bool Equals(object? obj) => obj is Money other && Equals(other);
    public override int GetHashCode() => Kopecks.GetHashCode();
    public int CompareTo(Money other) => Kopecks.CompareTo(other.Kopecks);

    public override string ToString()
    {
        long absKopecks = Math.Abs(Kopecks);
        string sign = Kopecks < 0 ? "-" : string.Empty;
        return $"{sign}{absKopecks / 100},{absKopecks % 100:D2} руб.";
    }
}