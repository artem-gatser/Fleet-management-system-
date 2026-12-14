namespace RentalFleet;

// Класс политики ценообразования с полем-делегатом Func<int, Money> (аналог std::function в поле)
public sealed class RentalPricingPolicy
{
    private Func<int, Money> _calculateFee;

    public RentalPricingPolicy(Func<int, Money> calculateFee)
    {
        _calculateFee = calculateFee ?? throw new ArgumentNullException(nameof(calculateFee));
    }

    public void SetPolicy(Func<int, Money> calculateFee)
    {
        _calculateFee = calculateFee ?? throw new ArgumentNullException(nameof(calculateFee));
    }

    public Money CalculateForHours(int hours) => _calculateFee(hours);
}

public static class PolicyAndCaptureDemo
{
    public static void RunCaptureDemo(List<RentalRecord> records)
    {
        Console.WriteLine();
        Console.WriteLine("Захват переменных в лямбдах C#");

        int minHours = 5;

        // В C# лямбда захватывает саму переменную minHours, а не её снимок на момент создания
        Func<RentalRecord, bool> thresholdPredicate = rec => rec.RentalHours > minHours;

        Console.WriteLine($"До изменения minHours ({minHours}): подходящих записей = {records.Count(thresholdPredicate)}");

        minHours = 15;

        Console.WriteLine($"После изменения minHours ({minHours}): подходящих записей = {records.Count(thresholdPredicate)}");
    }

    public static void RunPricingPolicyDemo()
    {
        Console.WriteLine();
        Console.WriteLine("Func<T, TResult> в поле (смена поведения)");

        // 1. Базовый тариф: 500 руб. за час
        var policy = new RentalPricingPolicy(hours => new Money(500m) * hours);
        Console.WriteLine($"Базовый тариф (6 ч): {policy.CalculateForHours(6)}");

        // 2. Замена поведения: 350 руб./ч, но не более 3000 руб.
        policy.SetPolicy(hours =>
        {
            Money raw = new Money(350m) * hours;
            Money cap = new Money(3000m);
            return raw.Amount <= cap.Amount ? raw : cap;
        });

        Console.WriteLine($"Ограниченный тариф (6 ч): {policy.CalculateForHours(6)}");
        Console.WriteLine($"Ограниченный тариф (12 ч): {policy.CalculateForHours(12)}");
    }

    // Замена обобщённых лямбд в C#: обобщённый метод с параметром типа T
    public static void PrintItems<T>(IEnumerable<T> items)
    {
        Console.WriteLine($"  Элементы ({typeof(T).Name}): {string.Join(", ", items)}");
    }

    public static void RunGenericReplacementDemo()
    {
        Console.WriteLine();
        Console.WriteLine("Замена обобщённых лямбд в C#");

        PrintItems([new Money(500m), new Money(1250.50m), new Money(800m)]);
        PrintItems(["Иванов", "Петров", "Сидорова"]);
        PrintItems([3, 7, 12]);
    }
}