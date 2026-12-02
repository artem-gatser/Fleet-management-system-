using System;

namespace Rental
{
    public class RentalException : Exception
    {
        public RentalException(string message) : base(message)
        {
        }
    }
}