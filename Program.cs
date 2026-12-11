using RentalFleet;

var fleet = new List<BaseVehicle>();

FleetDemos.RunContainersDemo(fleet);
FleetDemos.RunAlgorithmsAndLambdasDemo(fleet);
FleetDemos.RunPaymentSwitchDemo();

var sampleRecords = new List<RentalRecord>
{
    new("Орлов", "Toyota Camry", 6, Money.Zero, true),
    new("Морозова", "Hyundai Ioniq 5", 14, new Money(750m), false),
    new("Волков", "Volvo FH16 Electric", 18, Money.Zero, true)
};

PolicyAndCaptureDemo.RunCaptureDemo(sampleRecords);
PolicyAndCaptureDemo.RunPricingPolicyDemo();
PolicyAndCaptureDemo.RunGenericReplacementDemo();