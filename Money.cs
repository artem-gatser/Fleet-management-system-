using System;
using System.Globalization;

namespace Rental
{
    public readonly struct Money : IEquatable<Money>, IComparable<Money>
    {
        private const long KopecksPerRuble = 100;
        public long Kopecks { get; }

        public Money(long kopecks)
        {
            Kopecks = kopecks;
        }

        // Видно всем классам в текущей сборке, но недоступно из других сборок
        internal string DebugFormat() => $"Money[kopecks={Kopecks}]";

        public static Money FromRubles(long rubles, int kopecks = 0)
        {
            return new Money(rubles * KopecksPerRuble + kopecks);
        }

        public static Money operator +(Money left, Money right)
        {
            return new Money(left.Kopecks + right.Kopecks);
        }

        public static Money operator *(Money amount, int multiplier)
        {
            return new Money(amount.Kopecks * multiplier);
        }

        public static Money operator *(int multiplier, Money amount)
        {
            return new Money(amount.Kopecks * multiplier);
        }

        // == и != перегружаются только парой и опираются на Equals
        public static bool operator ==(Money left, Money right)
        {
            return left.Equals(right);
        }

        public static bool operator !=(Money left, Money right)
        {
            return !left.Equals(right);
        }

        public bool Equals(Money other)
        {
            return Kopecks == other.Kopecks;
        }

        public override bool Equals(object? obj)
        {
            return obj is Money other && Equals(other);
        }

        public override int GetHashCode()
        {
            return Kopecks.GetHashCode();
        }

        public int CompareTo(Money other)
        {
            return Kopecks.CompareTo(other.Kopecks);
        }

        public override string ToString()
        {
            long abs = Math.Abs(Kopecks);
            string sign = Kopecks < 0 ? "-" : string.Empty;
            return string.Format(
                CultureInfo.InvariantCulture,
                "{0}{1},{2:D2} rub.",
                sign,
                abs / KopecksPerRuble,
                abs % KopecksPerRuble);
        }
    }
}