#pragma once

#include <memory>
#include <string>
#include <vector>

#include "BaseVehicle.hpp"
#include "Money.hpp"

namespace rental
{
    struct RentalRecord
    {
        std::string clientName{};
        std::string vehicleModel{};
        int rentalHours{ 0 };
        Money penalty{};
        bool completed{ false };
    };

    void RunAlgorithmsDemo(std::vector<std::unique_ptr<BaseVehicle>>& fleet);
} // namespace rental