using System.Runtime.InteropServices;

namespace RentalFleet;

public static class FleetDemos
{
    // Почасовые тарифы по категориям (аналог std::array)
    private static readonly Money[] HourlyRates =
    [
        new Money(950m),  // Passenger
        new Money(1600m)  // Cargo
    ];

    // Подсчёт суммы элементов по срезу без выделения дополнительной памяти (аналог std::span)
    private static Money SumSpan(ReadOnlySpan<Money> span)
    {
        Money total = Money.Zero;
        foreach (Money item in span)
        {
            total += item;
        }
        return total;
    }

    public static void RunContainersDemo(List<BaseVehicle> fleet)
    {
        // Пустая строка для визуального отделения абзацев в консоли
        Console.WriteLine();
        Console.WriteLine("Контейнеры и ReadOnlySpan<T>");

        // List<T> — основной список транспорта (аналог std::vector)
        fleet.Add(new Car(101UL, "Toyota Camry", 92.0, 18500.0, 4));
        fleet.Add(new Truck(102UL, "Volvo FH16 Electric", 85.0, 12400.0, 18.5));
        fleet.Add(new Car(103UL, "Hyundai Ioniq 5", 78.0, 9300.0, 5));

        Console.WriteLine("Автопарк (List<BaseVehicle>):");
        foreach (BaseVehicle vehicle in fleet)
        {
            Console.WriteLine($"  {vehicle}");
        }

        Console.WriteLine();

        // Массив T[] — тарифы по категориям (аналог std::array)
        Console.WriteLine($"Тариф Cargo: {HourlyRates[(int)VehicleCategory.Cargo]}");

        // LinkedList<T> — очередь бронирования (аналог std::list)
        var reservationQueue = new LinkedList<string>(["Иванов", "Петров", "Сидорова"]);
        reservationQueue.AddLast("Смирнов");
        LinkedListNode<string>? secondNode = reservationQueue.First?.Next;
        if (secondNode is not null)
        {
            reservationQueue.Remove(secondNode); // Удаляем "Петров"
        }

        // SortedDictionary<TKey, TValue> — задолженности клиентов (аналог std::map)
        var clientDebts = new SortedDictionary<string, Money>
        {
            ["Петров"] = new Money(1200m),
            ["Иванов"] = new Money(350m)
        };
        clientDebts["Сидорова"] = clientDebts.GetValueOrDefault("Сидорова") + new Money(500m);

        Console.WriteLine("Задолженности (SortedDictionary):");
        foreach (var (client, debt) in clientDebts)
        {
            Console.WriteLine($"  {client}: {debt}");
        }

        Console.WriteLine();

        // ReadOnlySpan<T> — подсчёт суммы для массива, всего списка и его среза (аналог std::span)
        var invoices = new List<Money>
        {
            new Money(1500m),
            new Money(2300.50m),
            new Money(900m)
        };

        Console.WriteLine($"Сумма всех тарифов (T[]): {SumSpan(HourlyRates)}");
        ReadOnlySpan<Money> invoiceSpan = CollectionsMarshal.AsSpan(invoices);
        Console.WriteLine($"Сумма всех счетов (List<T> span): {SumSpan(invoiceSpan)}");
        Console.WriteLine($"Сумма первых двух счетов (ReadOnlySpan<T>): {SumSpan(invoiceSpan[..2])}");
    }

    public static void RunAlgorithmsAndLambdasDemo(List<BaseVehicle> fleet)
    {
        Console.WriteLine();
        Console.WriteLine("Алгоритмы LINQ и лямбда-выражения");

        var records = new List<RentalRecord>
        {
            new("Иванов", "Toyota Camry", 4, Money.Zero, true),
            new("Петров", "Volvo FH16 Electric", 18, new Money(1200m), false),
            new("Сидорова", "Hyundai Ioniq 5", 9, new Money(350m), false),
            new("Козлов", "Volvo FH16 Electric", 2, Money.Zero, false)
        };

        // Сортировка транспорта по модели через List.Sort и лямбду
        fleet.Sort((left, right) => string.Compare(left.Model, right.Model, StringComparison.Ordinal));
        Console.WriteLine("Автопарк после сортировки по модели:");
        foreach (BaseVehicle vehicle in fleet)
        {
            Console.WriteLine($"  {vehicle}");
        }

        Console.WriteLine();

        // Поиск первой записи с ненулевым штрафом (аналог find_if)
        RentalRecord? firstPenalized = records.Find(rec => rec.Penalty.Amount > 0m);
        if (firstPenalized is not null)
        {
            Console.WriteLine($"Первый штраф для клиента: {firstPenalized.ClientName} ({firstPenalized.Penalty})");
        }

        // Поиск конкретного значения в списке (аналог find / contains)
        var clients = new List<string> { "Иванов", "Петров", "Сидорова", "Козлов" };
        int sidorovaIndex = clients.IndexOf("Сидорова");
        if (sidorovaIndex >= 0)
        {
            Console.WriteLine($"Клиент найден по индексу {sidorovaIndex}: {clients[sidorovaIndex]}");
        }

        // Минимум и максимум по длительности аренды (аналог min_element / max_element)
        RentalRecord? shortest = records.MinBy(rec => rec.RentalHours);
        RentalRecord? longest = records.MaxBy(rec => rec.RentalHours);
        if (shortest is not null && longest is not null)
        {
            Console.WriteLine($"Мин. часов: {shortest.RentalHours} ({shortest.ClientName}), макс.: {longest.RentalHours} ({longest.ClientName})");
        }

        Console.WriteLine();

        // Копирование всего списка и копирование по условию (аналог copy / copy_if)
        List<RentalRecord> allCopy = records.ToList();
        List<RentalRecord> activeRentals = records.Where(rec => !rec.Completed).ToList();
        Console.WriteLine($"Скопировано всего: {allCopy.Count}, активных аренд: {activeRentals.Count}");

        // Преобразование в новый список (аналог transform / views::transform)
        List<Money> doubledPenalties = records.Select(rec => rec.Penalty * 2).ToList();
        Console.WriteLine($"Удвоенный штраф для 2-й записи: {doubledPenalties[1]}");

        // Проверка наличия элемента по условию (аналог any_of)
        bool hasLongRental = records.Any(rec => rec.RentalHours > 15);
        Console.WriteLine($"Есть ли аренда дольше 15 часов: {(hasLongRental ? "да" : "нет")}");

        // Фильтрация и проекция через LINQ (аналог views::filter + views::transform)
        IEnumerable<string> heavyClientNames = records
            .Where(rec => rec.RentalHours >= 9)
            .Select(rec => rec.ClientName);
        Console.WriteLine($"Клиенты с арендой от 9 ч: {string.Join(", ", heavyClientNames)}");

        // Удаление по значению и по предикату (аналог remove / remove_if + erase)
        clients.Remove("Козлов");
        records.RemoveAll(rec => rec.Completed || rec.RentalHours < 5);
        Console.WriteLine($"Осталось записей после очистки: {records.Count}");
    }

    public static void RunPaymentSwitchDemo()
    {
        Console.WriteLine();
        Console.WriteLine("Обработка оплат через switch-выражение");

        PaymentMethod[] payments =
        [
            new CashPayment(new Money(1500m)),
            new CardPayment(new Money(3200.50m), "8841"),
            new PromoWriteOff("корпоративный бонус")
        ];

        // Сопоставление с образцом заменяет std::visit
        foreach (PaymentMethod payment in payments)
        {
            string line = payment switch
            {
                CashPayment cash => $"Наличные: {cash.Amount}",
                CardPayment card => $"Карта *{card.CardLastFour}, сумма: {card.Amount}",
                PromoWriteOff promo => $"Списание ({promo.Reason})",
                _ => "Неизвестный способ оплаты"
            };
            Console.WriteLine($"  {line}");
        }
    }
}