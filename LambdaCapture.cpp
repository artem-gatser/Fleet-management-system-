#include "LambdaCapture.hpp"

#include <algorithm>
#include <iostream>
#include <utility>

namespace rental
{
    FleetMonitor::FleetMonitor(std::vector<RentalRecord> records, int minHoursThreshold)
        : m_minHoursThreshold{ minHoursThreshold }
        , m_records{ std::move(records) }
    {}

    void FleetMonitor::SetMinHoursThreshold(int newThreshold) noexcept
    {
        m_minHoursThreshold = newThreshold;
    }

    std::size_t FleetMonitor::CountLongRentals() const
    {
        return static_cast<std::size_t>(std::ranges::count_if(
            m_records,
            [this](const RentalRecord& rec) {
                return rec.rentalHours >= m_minHoursThreshold;
            }));
    }

    void RunLambdaCaptureDemo(const std::vector<RentalRecord>& records)
    {
        std::cout << "Variable capture in lambdas\n";

        int minHours = 5;

        // Захват по значению: внутри лямбды сохраняется копия minHours (5) на момент создания
        auto byValue = [minHours](const RentalRecord& rec) {
            return rec.rentalHours > minHours;
            };

        // Захват по ссылке: лямбда обращается к самой переменной minHours
        auto byReference = [&minHours](const RentalRecord& rec) {
            return rec.rentalHours > minHours;
            };

        std::cout << "Before changing threshold (minHours = " << minHours << "):\n";
        std::cout << "  [minHours] (copy): " << std::ranges::count_if(records, byValue) << "\n";
        std::cout << "  [&minHours] (reference): " << std::ranges::count_if(records, byReference) << "\n";

        // Меняем переменную после создания обеих лямбд
        minHours = 15;

        std::cout << "After changing threshold (minHours = " << minHours << "):\n";
        std::cout << "  [minHours] (copy, still threshold 5): "
            << std::ranges::count_if(records, byValue) << "\n";
        std::cout << "  [&minHours] (reference, new threshold 15): "
            << std::ranges::count_if(records, byReference) << "\n";

        // Захват [this] в методе класса
        FleetMonitor monitor{ records, 8 };
        std::cout << "FleetMonitor threshold = 8, records >= 8 h: "
            << monitor.CountLongRentals() << "\n";

        monitor.SetMinHoursThreshold(15);
        std::cout << "FleetMonitor threshold updated to 15, records >= 15 h: "
            << monitor.CountLongRentals() << "\n";
    }
} // namespace rental