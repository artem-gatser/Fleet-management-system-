#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

namespace rental
{

    // Исключение для некорректных входных аргументов (логическая ошибка вызывающего кода)
    class InvalidRentalParameterException : public std::logic_error
    {
    public:
        explicit InvalidRentalParameterException(std::string_view reason)
            : std::logic_error{ "Invalid rental parameter: " + std::string(reason) }
        {}
    };

    // Базовый класс исключений, связанных с нарушением бизнес-правил предметной области
    class RentalDomainException : public std::runtime_error
    {
    public:
        explicit RentalDomainException(std::string_view message)
            : std::runtime_error{ std::string(message) }
        {}
    };

    // Правило 2: транспортное средство недоступно (статус отличается от Available)
    class VehicleUnavailableException : public RentalDomainException
    {
    public:
        VehicleUnavailableException(std::string_view vehicleInfo, std::string_view reason)
            : RentalDomainException{
                  "Vehicle [" + std::string(vehicleInfo) + "] is unavailable for rent: " + std::string(reason) }
        {}
    };

    // Правило 1: недостаточный водительский стаж клиента (например, менее 3 лет для грузового авто)
    class InsufficientExperienceException : public RentalDomainException
    {
    public:
        InsufficientExperienceException(std::string_view clientName, std::uint32_t actualYears,
            std::uint32_t requiredYears)
            : RentalDomainException{
                  "Client \"" + std::string(clientName) + "\" has insufficient driving experience ("
                  + std::to_string(actualYears) + " yrs), minimum required is "
                  + std::to_string(requiredYears) + " yrs" }
        {}
    };

    // Правило 3: уровень заряда батареи электромобиля ниже минимального порога (20%)
    class LowBatteryException : public RentalDomainException
    {
    public:
        LowBatteryException(std::string_view vehicleInfo, double currentPercent, double minPercent)
            : RentalDomainException{
                  "Electric vehicle [" + std::string(vehicleInfo) + "] has low battery level ("
                  + std::to_string(static_cast<int>(currentPercent)) + "%), minimum required is "
                  + std::to_string(static_cast<int>(minPercent)) + "%" }
        {}
    };

    // Правило 6: попытка изменить завершённый договор аренды
    class ContractImmutableException : public RentalDomainException
    {
    public:
        explicit ContractImmutableException(std::uint64_t contractId)
            : RentalDomainException{
                  "Contract #" + std::to_string(contractId) + " is completed and cannot be modified" }
        {}
    };

    // Ошибка поиска: запрошенное ТС, клиент или договор не найдены в системе
    class EntityNotFoundException : public RentalDomainException
    {
    public:
        explicit EntityNotFoundException(std::string_view details)
            : RentalDomainException{ "Entity not found: " + std::string(details) }
        {}
    };

} // namespace rental