#pragma once

#include <stdexcept>
#include <string>
#include <string_view>

namespace rental
{
    // Ошибка некорректных параметров запроса (логическая ошибка вызывающего кода)
    class InvalidRentalParameterException : public std::logic_error
    {
    public:
        explicit InvalidRentalParameterException(std::string_view reason)
            : std::logic_error{ "Invalid rental parameter: " + std::string(reason) }
        {
        }
    };

    // Ошибка недоступности транспорта во время выполнения (уже в аренде / низкий заряд)
    class VehicleUnavailableException : public std::runtime_error
    {
    public:
        explicit VehicleUnavailableException(std::string_view vehicleInfo, std::string_view reason)
            : std::runtime_error{
                  "Vehicle [" + std::string(vehicleInfo) + "] unavailable for rent: " + std::string(reason)
        }
        {
        }
    };
} // namespace rental