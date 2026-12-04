using System;

namespace Rental
{
    public interface IRentable
    {
        bool IsAvailableForRent { get; }
        void RentTo(string renterName, uint driverExperienceYears);
        void ReturnFromRent();
    }
}