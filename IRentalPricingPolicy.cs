using System;

namespace Rental
{
    public interface IRentalPricingPolicy
    {
        string PolicyName { get; }
        double CalculateCost(double dailyRate, uint days);
    }

    public sealed class StandardPricingPolicy : IRentalPricingPolicy
    {
        public string PolicyName => "Стандартный тариф";
        public double CalculateCost(double dailyRate, uint days) => dailyRate * days;
    }

    public sealed class DiscountPricingPolicy : IRentalPricingPolicy
    {
        public string PolicyName => "Скидка 20%";
        public double CalculateCost(double dailyRate, uint days) => dailyRate * days * 0.8;
    }
}