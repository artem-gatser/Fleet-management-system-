#pragma once

#include <string>
#include <variant>

#include "Money.hpp"

namespace rental
{
    struct CashPayment
    {
        Money amount{};
    };

    struct CardPayment
    {
        Money amount{};
        std::string cardLastFour{};
    };

    struct PromoWriteOff
    {
        std::string reason{};
    };

    using PaymentMethod = std::variant<CashPayment, CardPayment, PromoWriteOff>;

    void RunPaymentVariantDemo();
} // namespace rental