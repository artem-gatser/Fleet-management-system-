#pragma once

#include "IRentable.hpp"
#include "rental_exceptions.hpp"
#include <cstdint>
#include <iostream>
#include <string_view>

namespace rental
{
	// Выдаёт объект аренды через интерфейс IRentable — функция не знает конкретный класс объекта
	inline void IssueRental(IRentable& item, std::string_view renterName, std::uint32_t renterExperienceYears)
	{
		// Проверяем доступность объекта по контракту интерфейса (полиморфный вызов)
		if (!item.IsAvailableForRent())
		{
			std::cout << "[RentalService] Object is currently unavailable for rent.\n";
			return;
		}

		// Оформляем выдачу клиенту через метод интерфейса
		item.RentTo(renterName, renterExperienceYears);
		std::cout << "[RentalService] Successfully rented to " << renterName << ".\n";
	}

	// Завершает аренду и возвращает объект через интерфейс IRentable
	inline void CompleteRental(IRentable& item)
	{
		// Сообщаем объекту о возврате из аренды по единому контракту
		item.ReturnFromRent();
		std::cout << "[RentalService] Rental completed, object returned.\n";
	}

	// Вариант с исключениями (для пункта 7): при нарушении правила бросает исключение
	inline void IssueRentalOrThrow(IRentable& item, std::string_view renterName, std::uint32_t renterExperienceYears)
	{
		if (renterName.empty())
		{
			throw InvalidRentalParameterException("renter name must not be empty");
		}

		// Проверка идёт до изменения состояния (строгая гарантия безопасности исключений)
		if (!item.IsAvailableForRent())
		{
			throw VehicleUnavailableException("IRentable item", "already rented or unavailable");
		}

		item.RentTo(renterName, renterExperienceYears);
		std::cout << "[RentalService] Issued to " << renterName << ".\n";
	}
} // namespace rental