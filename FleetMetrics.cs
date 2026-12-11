using System;
using System.Numerics;

namespace Rental
{
    public static class FleetMetrics
    {
        private const double PercentMultiplier = 100.0;
        public static double Percent<T>(T part, T whole) where T : INumber<T>
        {
            if (T.IsZero(whole))
            {
                throw new DivideByZeroException("Whole value must not be zero.");
            }

            double partValue = double.CreateChecked(part);
            double wholeValue = double.CreateChecked(whole);
            return (partValue / wholeValue) * PercentMultiplier;
        }
    }
}