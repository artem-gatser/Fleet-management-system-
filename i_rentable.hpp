#pragma once

#include "client.hpp"

namespace rental
{

    // Контракт объекта, который может быть выдан в аренду клиенту и возвращён на проверку
    class IRentable
    {
    public:
        virtual ~IRentable() = default;

        // Выдаёт объект в аренду клиенту после проверки всех бизнес-правил
        virtual void RentTo(const Client& client) = 0;

        // Переводит возвращённый объект в состояние приёмочной проверки
        virtual void BeginReturnInspection() = 0;

        // Возвращает true, если объект прямо сейчас готов к выдаче в аренду
        [[nodiscard]] virtual bool IsAvailableForRent() const noexcept = 0;
    };

} // namespace rental