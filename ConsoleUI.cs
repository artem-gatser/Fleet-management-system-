using System.Globalization;

namespace Rental;

// Консольный интерфейс прототипа системы управления автопарком
public sealed class ConsoleUI
{
    private readonly FleetSystem _system;

    public ConsoleUI(FleetSystem system)
    {
        _system = system ?? throw new ArgumentNullException(nameof(system));
    }

    public void Run()
    {
        bool isRunning = true;
        while (isRunning)
        {
            PrintMenu();
            int choice = ReadInt("Выберите пункт меню [0-11]: ");

            try
            {
                switch (choice)
                {
                    case 1: HandleShowFleet(); break;
                    case 2: HandleShowAvailableVehicles(); break;
                    case 3: HandleShowClients(); break;
                    case 4: HandleShowContracts(); break;
                    case 5: HandleCreateRental(); break;
                    case 6: HandleReturnVehicle(); break;
                    case 7: HandleMaintenanceAndCharging(); break;
                    case 8: HandleShowMaintenanceHistory(); break;
                    case 9: HandleRegisterClientOrCloneVehicle(); break;
                    case 10: HandleShowStatistics(); break;
                    case 11: HandleRunDomainScenarios(); break;
                    case 0:
                        isRunning = false;
                        Console.WriteLine("Выход из системы управления автопарком.");
                        break;
                    default:
                        Console.WriteLine("Неизвестный пункт меню. Введите число от 0 до 11.");
                        break;
                }
            }
            catch (RentalDomainException ex)
            {
                Console.WriteLine($"\n[НАРУШЕНИЕ ПРАВИЛА] {ex.Message}");
            }
            catch (ArgumentException ex)
            {
                Console.WriteLine($"\n[НЕКОРРЕКТНЫЙ ВВОД] {ex.Message}");
            }
            catch (Exception ex)
            {
                Console.WriteLine($"\n[ОШИБКА] {ex.Message}");
            }
        }
    }

    private static void PrintSeparator() =>
        Console.WriteLine("------------------------------------------------------------------------");

    private static void PrintMenu()
    {
        PrintSeparator();
        Console.WriteLine("СИСТЕМА УПРАВЛЕНИЯ АВТОПАРКОМ — ГЛАВНОЕ МЕНЮ (C#)");
        PrintSeparator();
        Console.WriteLine(" 1. Показать все ТС (сортировка по инв. номеру или ставке)");
        Console.WriteLine(" 2. Показать только доступные для аренды ТС");
        Console.WriteLine(" 3. Показать всех клиентов");
        Console.WriteLine(" 4. Показать все договоры аренды");
        Console.WriteLine(" 5. Оформить аренду (создать договор)");
        Console.WriteLine(" 6. Принять возврат ТС (осмотр, штраф, авто-ТО)");
        Console.WriteLine(" 7. Техобслуживание и зарядка электромобилей");
        Console.WriteLine(" 8. Показать историю ТО транспортного средства");
        Console.WriteLine(" 9. Зарегистрировать клиента / Клонировать ТС (Прототип)");
        Console.WriteLine("10. Показать статистику и аналитику автопарка");
        Console.WriteLine("11. Автопроверка сценариев (Сценарии 1-3 и Правила 1-6)");
        Console.WriteLine(" 0. Выход");
        PrintSeparator();
    }

    private static string ReadLine(string prompt)
    {
        while (true)
        {
            Console.Write(prompt);
            string? input = Console.ReadLine();
            if (input is null) return string.Empty;
            if (!string.IsNullOrWhiteSpace(input)) return input.Trim();
            Console.WriteLine("Ввод не может быть пустым. Попробуйте ещё раз.");
        }
    }

    private static int ReadInt(string prompt)
    {
        while (true)
        {
            Console.Write(prompt);
            if (int.TryParse(Console.ReadLine(), out int value)) return value;
            Console.WriteLine("Некорректное целое число. Попробуйте ещё раз.");
        }
    }

    private static uint ReadUint(string prompt)
    {
        while (true)
        {
            Console.Write(prompt);
            if (uint.TryParse(Console.ReadLine(), out uint value)) return value;
            Console.WriteLine("Некорректное неотрицательное число. Попробуйте ещё раз.");
        }
    }

    private static ulong ReadUlong(string prompt)
    {
        while (true)
        {
            Console.Write(prompt);
            if (ulong.TryParse(Console.ReadLine(), out ulong value)) return value;
            Console.WriteLine("Некорректный ID. Попробуйте ещё раз.");
        }
    }

    private static double ReadDouble(string prompt)
    {
        while (true)
        {
            Console.Write(prompt);
            string? raw = Console.ReadLine()?.Replace(',', '.');
            if (double.TryParse(raw, NumberStyles.Float, CultureInfo.InvariantCulture, out double value))
                return value;
            Console.WriteLine("Некорректное дробное число. Попробуйте ещё раз.");
        }
    }

    private static PricingPolicyKind ReadPricingPolicy()
    {
        Console.WriteLine("Выберите тарифную политику:");
        Console.WriteLine("  1. Стандартный (ставка 100%, штраф 150%)");
        Console.WriteLine("  2. Льготный (-20%, штраф 120%)");
        Console.WriteLine("  3. Долгосрочный (-15% от 5 сут., штраф 2000 руб./сут.)");

        while (true)
        {
            switch (ReadInt("Тариф [1-3]: "))
            {
                case 1: return PricingPolicyKind.Standard;
                case 2: return PricingPolicyKind.Discount;
                case 3: return PricingPolicyKind.LongTerm;
                default: Console.WriteLine("Введите 1, 2 или 3."); break;
            }
        }
    }

    private void HandleShowFleet()
    {
        int mode = ReadInt("Сортировка: 1 — по инв. номеру, 2 — по суточной ставке: ");
        Console.WriteLine("\n--- КАТАЛОГ АВТОПАРКА ---");

        IEnumerable<BaseVehicle> vehicles = mode == 2
            ? _system.GetVehiclesSortedByDailyRate()
            : _system.AllVehicles;

        foreach (BaseVehicle vehicle in vehicles)
        {
            Console.WriteLine($"  {vehicle}");
        }
    }

    private void HandleShowAvailableVehicles()
    {
        List<BaseVehicle> available = _system.GetAvailableVehicles();
        Console.WriteLine($"\n--- ДОСТУПНЫЕ ТС ({available.Count}) ---");

        if (available.Count == 0)
        {
            Console.WriteLine("  Сейчас нет транспортных средств, доступных для аренды.");
            return;
        }

        foreach (BaseVehicle vehicle in available)
        {
            Console.WriteLine($"  {vehicle}");
        }
    }

    private void HandleShowClients()
    {
        Console.WriteLine($"\n--- ЗАРЕГИСТРИРОВАННЫЕ КЛИЕНТЫ ({_system.AllClients.Count}) ---");
        foreach (Client client in _system.AllClients)
        {
            Console.WriteLine($"  {client}");
        }
    }

    private void HandleShowContracts()
    {
        Console.WriteLine($"\n--- ДОГОВОРЫ АРЕНДЫ ({_system.AllContracts.Count}) ---");
        if (_system.AllContracts.Count == 0)
        {
            Console.WriteLine("  Договоры аренды ещё не оформлялись.");
            return;
        }

        foreach (RentalContract contract in _system.AllContracts)
        {
            Console.WriteLine($"  {contract}");
        }
    }

    private void HandleCreateRental()
    {
        HandleShowClients();
        HandleShowAvailableVehicles();

        ulong clientId = ReadUlong("\nВведите ID клиента: ");
        int inventoryNumber = ReadInt("Введите инвентарный номер ТС: ");
        uint days = ReadUint("Введите плановый срок аренды (сут.): ");
        PricingPolicyKind policy = ReadPricingPolicy();

        ulong contractId = _system.CreateRental(clientId, inventoryNumber, days, policy);
        RentalContract? created = _system.FindContractById(contractId);

        Console.WriteLine("\n[OK] Договор аренды успешно оформлен:");
        if (created is not null)
        {
            Console.WriteLine($"  {created}");
        }
    }

    private void HandleReturnVehicle()
    {
        HandleShowContracts();

        ulong contractId = ReadUlong("\nВведите ID активного договора для закрытия: ");
        uint actualDays = ReadUint("Введите фактический срок аренды (сут.): ");
        double addedMileage = ReadDouble("Введите пройденный пробег (км): ");
        string date = ReadLine("Введите дату осмотра (например, 2026-12-17): ");

        double? updatedBattery = null;
        if (_system.FindContractById(contractId)?.Vehicle is ElectricCar)
        {
            updatedBattery = ReadDouble("Введите оставшийся уровень заряда (%): ");
        }

        ReturnOutcome outcome = _system.ReturnVehicle(contractId, actualDays, addedMileage, date, updatedBattery);
        Console.WriteLine($"\n[OK] {FleetSystem.FormatReturnOutcome(outcome)}");
    }

    private void HandleMaintenanceAndCharging()
    {
        Console.WriteLine("\n1. Отправить ТС на внеплановое ТО");
        Console.WriteLine("2. Завершить ТО транспортного средства");
        Console.WriteLine("3. Зарядить электромобиль до 100%");

        int choice = ReadInt("Выберите действие [1-3]: ");
        int inventoryNumber = ReadInt("Введите инвентарный номер ТС: ");

        if (choice == 1)
        {
            string desc = ReadLine("Введите описание работ: ");
            int costRubles = ReadInt("Введите стоимость ТО (руб.): ");
            string date = ReadLine("Введите дату ТО (например, 2026-12-17): ");

            ulong recordId = _system.SendVehicleToMaintenance(inventoryNumber, desc, new Money(costRubles), date);
            Console.WriteLine($"[OK] ТС №{inventoryNumber} отправлено на ТО (Запись №{recordId}).");
        }
        else if (choice == 2)
        {
            _system.CompleteVehicleMaintenance(inventoryNumber);
            Console.WriteLine($"[OK] ТО завершено. ТС №{inventoryNumber} снова доступно для аренды.");
        }
        else if (choice == 3)
        {
            _system.RechargeElectricCar(inventoryNumber);
            Console.WriteLine($"[OK] Электромобиль №{inventoryNumber} заряжен до 100%.");
        }
        else
        {
            Console.WriteLine("Неизвестное действие.");
        }
    }

    private void HandleShowMaintenanceHistory()
    {
        int inventoryNumber = ReadInt("Введите инвентарный номер ТС: ");
        BaseVehicle vehicle = _system.FindVehicleByNumber(inventoryNumber)
            ?? throw new EntityNotFoundException($"ТС №{inventoryNumber}");

        Console.WriteLine($"\n--- ИСТОРИЯ ТО ДЛЯ {vehicle.Model} (№{vehicle.InventoryNumber}) ---");
        if (vehicle.MaintenanceHistory.Count == 0)
        {
            Console.WriteLine("  Записей о ТО пока нет.");
            return;
        }

        foreach (MaintenanceRecord record in vehicle.MaintenanceHistory)
        {
            Console.WriteLine($"  {record}");
        }
    }

    private void HandleRegisterClientOrCloneVehicle()
    {
        Console.WriteLine("\n1. Зарегистрировать нового клиента");
        Console.WriteLine("2. Клонировать существующее ТС в автопарк (паттерн Прототип)");
        int choice = ReadInt("Выберите действие [1-2]: ");

        if (choice == 1)
        {
            string name = ReadLine("Введите ФИО клиента: ");
            uint age = ReadUint("Введите возраст клиента: ");
            uint expYears = ReadUint("Введите водительский стаж (лет): ");

            ulong newId = _system.RegisterClient(name, age, expYears);
            Console.WriteLine($"[OK] Зарегистрирован клиент №{newId}.");
        }
        else if (choice == 2)
        {
            int sourceId = ReadInt("Введите инвентарный номер исходного ТС: ");
            int clonedId = _system.CloneVehicleToFleet(sourceId);
            BaseVehicle? cloned = _system.FindVehicleByNumber(clonedId);
            Console.WriteLine($"[OK] ТС №{sourceId} клонировано -> новый инв. номер №{clonedId}:");
            if (cloned is not null)
            {
                Console.WriteLine($"  {cloned}");
            }
        }
        else
        {
            Console.WriteLine("Неизвестное действие.");
        }
    }

    private void HandleShowStatistics()
    {
        FleetStatistics stats = _system.GetStatistics();

        Console.WriteLine("\n--- СТАТИСТИКА АВТОПАРКА ---");
        Console.WriteLine($"  Всего ТС:            {stats.TotalVehicles} (доступно: {stats.AvailableVehicles} [{stats.AvailabilityPercent:F1}%], в аренде: {stats.RentedVehicles}, на ТО: {stats.InMaintenanceVehicles})");

        string byType = string.Join(", ", stats.VehiclesByKind.Select(kv => $"{kv.Key}={kv.Value}"));
        Console.WriteLine($"  По типам ТС:         {byType}");
        Console.WriteLine($"  Клиентов в базе:     {stats.TotalClients}");
        Console.WriteLine($"  Договоров всего:     {stats.TotalContracts} (активных: {stats.ActiveContracts}, завершённых: {stats.CompletedContracts})");
        Console.WriteLine($"  Выручка (закрытые):  {stats.TotalRevenue}");
        Console.WriteLine($"  Штрафы за просрочку: {stats.TotalPenalties}");
        Console.WriteLine($"  Затраты на ТО:       {stats.TotalMaintenanceCost}");
    }

    private static void HandleRunDomainScenarios()
    {
        var sandbox = new FleetSystem();

        Console.WriteLine("\n========================================================================");
        Console.WriteLine("АВТОПРОВЕРКА СЦЕНАРИЕВ ПРЕДМЕТНОЙ ОБЛАСТИ (1-3) И БИЗНЕС-ПРАВИЛ (1-6)");
        Console.WriteLine("========================================================================");

        int carId = sandbox.RegisterCar("Toyota Camry", 15000.0, new Money(3500), 5);
        int truckId = sandbox.RegisterTruck("Volvo FH16", 40000.0, new Money(6000), 18.0);
        int evOkId = sandbox.RegisterElectricCar("Hyundai Ioniq 5", 9600.0, new Money(4500), 85.0, 97.0);
        int evLowId = sandbox.RegisterElectricCar("Tesla Model 3", 12000.0, new Money(5000), 15.0, 95.0);

        ulong expClientId = sandbox.RegisterClient("Иван Петров", 31, 7);
        ulong youngClientId = sandbox.RegisterClient("Алексей Смирнов", 20, 1);

        // Сценарий 1: успешная аренда легкового авто на 3 суток и чистый возврат
        Console.WriteLine("\n[Сценарий 1] Успешная аренда легкового авто (3 сут.) и чистый возврат:");
        ulong c1 = sandbox.CreateRental(expClientId, carId, 3, PricingPolicyKind.Standard);
        Console.WriteLine($"  Создан:  {sandbox.FindContractById(c1)}");
        Console.WriteLine($"  ТС в аренде: {sandbox.FindVehicleByNumber(carId)}");
        ReturnOutcome r1 = sandbox.ReturnVehicle(c1, 3, 240.0, "2026-12-17");
        Console.WriteLine($"  Возврат: {FleetSystem.FormatReturnOutcome(r1)}");
        Console.WriteLine($"  ТС после возврата: {sandbox.FindVehicleByNumber(carId)}");

        // Сценарий 2 / Правило 1: отказ в аренде грузовика при стаже < 3 лет
        Console.WriteLine("\n[Сценарий 2 / Правило 1] Отказ в аренде грузовика при стаже 1 год (< 3 лет):");
        try
        {
            sandbox.CreateRental(youngClientId, truckId, 2, PricingPolicyKind.Standard);
        }
        catch (InsufficientExperienceException ex)
        {
            Console.WriteLine($"  [ОЖИДАЕМЫЙ ОТКАЗ] {ex.Message}");
            Console.WriteLine($"  Статус грузовика: {BaseVehicle.FormatStatus(sandbox.FindVehicleByNumber(truckId)!.Status)}");
        }

        // Сценарий 3 / Правила 4 и 5: просрочка + превышение 10 000 км -> авто-ТО
        Console.WriteLine("\n[Сценарий 3 / Правила 4 и 5] Возврат электромобиля с просрочкой и авто-ТО (> 10 000 км):");
        ulong c3 = sandbox.CreateRental(expClientId, evOkId, 2, PricingPolicyKind.Standard);
        ReturnOutcome r3 = sandbox.ReturnVehicle(c3, 4, 10200.0, "2026-12-17", 42.0);
        Console.WriteLine($"  Возврат: {FleetSystem.FormatReturnOutcome(r3)}");
        Console.WriteLine($"  Состояние электромобиля: {sandbox.FindVehicleByNumber(evOkId)}");
        foreach (MaintenanceRecord item in sandbox.FindVehicleByNumber(evOkId)!.MaintenanceHistory)
        {
            Console.WriteLine($"  Автоматическая запись: {item}");
        }

        // Правило 2: нельзя арендовать ТС на ТО
        Console.WriteLine("\n[Правило 2] Попытка арендовать ТС в статусе «На ТО»:");
        try
        {
            sandbox.CreateRental(expClientId, evOkId, 1, PricingPolicyKind.Standard);
        }
        catch (VehicleUnavailableException ex)
        {
            Console.WriteLine($"  [ОЖИДАЕМЫЙ ОТКАЗ] {ex.Message}");
        }

        // Правило 3: нельзя арендовать электромобиль с зарядом < 20%
        Console.WriteLine("\n[Правило 3] Попытка арендовать электромобиль с зарядом 15% (< 20%):");
        try
        {
            sandbox.CreateRental(expClientId, evLowId, 1, PricingPolicyKind.Standard);
        }
        catch (LowBatteryException ex)
        {
            Console.WriteLine($"  [ОЖИДАЕМЫЙ ОТКАЗ] {ex.Message}");
        }

        // Правило 6: неизменяемость завершённого договора
        Console.WriteLine($"\n[Правило 6] Попытка изменить завершённый договор №{c1}:");
        try
        {
            sandbox.ChangeContractPricingPolicy(c1, PricingPolicyKind.Discount);
        }
        catch (ContractImmutableException ex)
        {
            Console.WriteLine($"  [ОЖИДАЕМЫЙ ОТКАЗ] {ex.Message}");
        }

        FleetStatistics stats = sandbox.GetStatistics();
        Console.WriteLine($"\n[Итог автопроверки] Выручка: {stats.TotalRevenue} | Штрафы: {stats.TotalPenalties} | ТО: {stats.TotalMaintenanceCost}");
    }
}