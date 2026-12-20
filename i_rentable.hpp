#pragma once

#include <cstdint>
#include <string_view>

namespace rental
{
	class IRentable
	{
	public:
		virtual ~IRentable() = default;

		virtual void RentTo(std::string_view renterName, std::uint32_t renterExperienceYears) = 0;
		virtual void ReturnFromRent() = 0;
		virtual bool IsAvailableForRent() const = 0;
	};
} // namespace rental