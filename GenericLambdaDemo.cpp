#include "GenericLambdaDemo.hpp"

#include <iostream>
#include <list>
#include <string>
#include <type_traits>
#include <variant>
#include <vector>

#include "Money.hpp"
#include "PaymentVariant.hpp"

namespace rental
{
    void RunGenericLambdaDemo()
    {
        std::cout << "Generic lambdas (auto, C++20 template lambdas, and std::visit)\n";

        // 1. Обобщённая лямбда с параметром auto для вывода контейнеров разных типов
        auto printContainer = [](const auto& container) {
            for (const auto& element : container)
            {
                std::cout << element << " ";
            }
            std::cout << "\n";
            };

        const std::vector<Money> fees{ Money{ 500, 0 }, Money{ 1250, 50 }, Money{ 800, 0 } };
        const std::list<std::string> clients{ "Ivanov", "Petrov", "Sidorova" };

        std::cout << "Amounts (std::vector<Money>): ";
        printContainer(fees);

        std::cout << "Clients (std::list<std::string>): ";
        printContainer(clients);

        // 2. Шаблонная лямбда C++20 с явным параметром шаблона
        auto printCountAndFirst = []<typename T>(const std::vector<T>&items) {
            std::cout << "Elements in vector: " << items.size();
            if (!items.empty())
            {
                std::cout << ", first: " << items.front();
            }
            std::cout << "\n";
        };

        printCountAndFirst(fees);
        const std::vector<int> hours{ 3, 7, 12 };
        printCountAndFirst(hours);

        // 3. Обобщённая лямбда в std::visit: суммируем все платежи, у которых есть поле amount
        const std::vector<PaymentMethod> payments{
            CashPayment{ Money{ 1500, 0 } },
            CardPayment{ Money{ 3200, 50 }, "8841" },
            PromoWriteOff{ "corporate bonus" }
        };

        Money totalPaid{};
        for (const PaymentMethod& payment : payments)
        {
            std::visit(
                [&totalPaid](const auto& concretePayment) {
                    if constexpr (requires { concretePayment.amount; })
                    {
                        totalPaid += concretePayment.amount;
                    }
                },
                payment);
        }

        std::cout << "Total paid in money (excluding write-offs): " << totalPaid << "\n";
    }
} // namespace rental