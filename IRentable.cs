namespace Rental;

public interface IRentable
{
    bool IsAvailableForRent { get; }
    void RentTo(Client client);
    void BeginReturnInspection();
}