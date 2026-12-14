#include <memory>
#include <vector>

#include "BaseVehicle.hpp"
#include "FleetAlgorithms.hpp"
#include "FleetContainers.hpp"
#include "GenericLambdaDemo.hpp"
#include "LambdaAlgorithms.hpp"
#include "LambdaCapture.hpp"
#include "Money.hpp"
#include "PaymentVariant.hpp"
#include "RentalPricingPolicy.hpp"

int main()
{
    std::vector<std::unique_ptr<rental::BaseVehicle>> fleet;
    std::cout << "\n";
    rental::RunContainersDemo(fleet);
    std::cout << "\n";
    rental::RunAlgorithmsDemo(fleet);

    std::cout << "\n";
    std::vector<rental::RentalRecord> extraRecords{
        { "Orlov", "Toyota Camry", 6, rental::Money{ 0, 0 }, true },
        { "Morozova", "Hyundai Ioniq 5", 14, rental::Money{ 750, 0 }, false },
        { "Volkov", "Volvo FH16 Electric", 18, rental::Money{ 0, 0 }, true }
    };
    std::cout << "\n";
    rental::RunLambdaAlgorithmsDemo(extraRecords);
    std::cout << "\n";
    rental::RunLambdaCaptureDemo(extraRecords);
    std::cout << "\n";
    rental::RunPaymentVariantDemo();
    std::cout << "\n";
    rental::RunPricingPolicyDemo();
    std::cout << "\n";
    rental::RunGenericLambdaDemo();
    return 0;
}