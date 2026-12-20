namespace Rental;

// Паттерн «Стратегия»: интерфейс политики расчёта стоимости аренды и штрафа
public interface IRentalPricingPolicy
{
    string PolicyName { get; }
    Money CalculateBaseCost(Money dailyRate, uint plannedDays);
    Money CalculateLatePenalty(Money dailyRate, uint overdueDays);
}

// Стандартный тариф: 100% суточной ставки, штраф 150% за каждый день просрочки
public sealed class StandardPricingPolicy : IRentalPricingPolicy
{
    public string PolicyName => "Стандартный (ставка 100%, штраф 150%)";

    public Money CalculateBaseCost(Money dailyRate, uint plannedDays) =>
        dailyRate * plannedDays;

    public Money CalculateLatePenalty(Money dailyRate, uint overdueDays) =>
        (dailyRate * overdueDays).ScaleByPercent(150);
}

// Льготный тариф со скидкой и сниженным штрафом (120%)
public sealed class DiscountPricingPolicy : IRentalPricingPolicy
{
    private readonly uint _discountPercent;

    public DiscountPricingPolicy(uint discountPercent)
    {
        if (discountPercent >= 100)
            throw new ArgumentException("Скидка должна быть в диапазоне [0, 99].", nameof(discountPercent));

        _discountPercent = discountPercent;
    }

    public string PolicyName => $"Льготный (-{_discountPercent}%, штраф 120%)";

    public Money CalculateBaseCost(Money dailyRate, uint plannedDays) =>
        (dailyRate * plannedDays).ScaleByPercent(100 - _discountPercent);

    public Money CalculateLatePenalty(Money dailyRate, uint overdueDays) =>
        (dailyRate * overdueDays).ScaleByPercent(120);
}

// Гибкий тариф на базе делегатов Func<Money, uint, Money>
public sealed class CustomPricingPolicy : IRentalPricingPolicy
{
    private readonly Func<Money, uint, Money> _baseCostFunc;
    private readonly Func<Money, uint, Money> _penaltyFunc;

    public string PolicyName { get; }

    public CustomPricingPolicy(
        string policyName,
        Func<Money, uint, Money> baseCostFunc,
        Func<Money, uint, Money> penaltyFunc)
    {
        if (string.IsNullOrWhiteSpace(policyName))
            throw new ArgumentException("Название тарифа не может быть пустым.", nameof(policyName));

        PolicyName = policyName.Trim();
        _baseCostFunc = baseCostFunc ?? throw new ArgumentNullException(nameof(baseCostFunc));
        _penaltyFunc = penaltyFunc ?? throw new ArgumentNullException(nameof(penaltyFunc));
    }

    public Money CalculateBaseCost(Money dailyRate, uint plannedDays) =>
        _baseCostFunc(dailyRate, plannedDays);

    public Money CalculateLatePenalty(Money dailyRate, uint overdueDays) =>
        _penaltyFunc(dailyRate, overdueDays);
}