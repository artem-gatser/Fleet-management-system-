#include "PaymentVariant.hpp"

#include <iostream>
#include <utility>
#include <vector>

namespace rental
{
    namespace
    {
        // Вспомогательный шаблон для объединения нескольких лямбд в один перегруженный вызов
        template <typename... Ts>
        struct Overloaded : Ts...
        {
            using Ts::operator()...;
        };
    } // namespace

    void RunPaymentVariantDemo()
    {
        // Набор различных вариантов оплаты аренды или штрафа
        const std::vector<PaymentMethod> payments{
            CashPayment{ Money{ 1500, 0 } },
            CardPayment{ Money{ 3200, 50 }, "8841" },
            PromoWriteOff{ "corporate bonus" }
        };

        std::cout << "Processing payments via std::variant and std::visit\n";
        for (const PaymentMethod& payment : payments)
        {
            std::visit(
                Overloaded{
                    [](const CashPayment& cash) {
                        std::cout << "Cash: " << cash.amount << "\n";
                    },
                    [](const CardPayment& card) {
                        std::cout << "Card *" << card.cardLastFour
                                  << ", amount: " << card.amount << "\n";
                    },
                    [](const PromoWriteOff& promo) {
                        std::cout << "Write-off (" << promo.reason << ")\n";
                    }
                },
                payment);
        }
    }
} // namespace rental