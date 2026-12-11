#pragma once

#include <cstddef>
#include <vector>

#include "FleetAlgorithms.hpp"

namespace rental
{
    class FleetMonitor
    {
    private:
        int m_minHoursThreshold{ 8 };
        std::vector<RentalRecord> m_records{};

    public:
        explicit FleetMonitor(std::vector<RentalRecord> records, int minHoursThreshold = 8);

        void SetMinHoursThreshold(int newThreshold) noexcept;
        [[nodiscard]] std::size_t CountLongRentals() const;
    };

    void RunLambdaCaptureDemo(const std::vector<RentalRecord>& records);
} // namespace rental