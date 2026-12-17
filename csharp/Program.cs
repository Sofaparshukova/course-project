
using Kitchen;

Console.WriteLine("\nЛАБА 7. Часть 2 - Контейнеры, лямбды\n");
var manager = new KitchenManager();
manager.AddLoan(new Loan { User = "Иванов", Product = "Молоко", OverdueDays = 0, Returned = true });
manager.AddLoan(new Loan { User = "Петров", Product = "Кефир", OverdueDays = 12, Returned = false });
manager.AddLoan(new Loan { User = "Сидорова", Product = "Сыр", OverdueDays = 40, Returned = false });
manager.AddLoan(new Loan { User = "Козлов", Product = "Мясо", OverdueDays = 2, Returned = false });

// 1.  Сортировка
Console.WriteLine("1. Сортировка по просрочке:");
manager.SortByOverdue();
foreach (var l in manager.Loans) Console.WriteLine("  " + l);

// 2.Поиск
Console.WriteLine("\n2. Первая просрочка:");
var first = manager.FindFirstOverdue();
if (first != null) Console.WriteLine("  " + first);

// 3. Все невозвращённые просрочки:
Console.WriteLine("\n3. Все невозвращённые просрочки:");
foreach (var l in manager.GetOverdueLoans()) Console.WriteLine("  " + l);

// 4.штрафы
Console.WriteLine("\n4. Штрафы:");
var fines = manager.GetAllFines();
Console.WriteLine("  Сумма: " + KitchenManager.TotalFines(fines.ToArray()));

// 5. Есть должник > 30 дней
Console.WriteLine("\n5. Есть должник > 30 дней? " + (manager.HasBigDebtor() ? "Да" : "Нет"));

// 6. Худшая просрочка
Console.WriteLine("\n6. Худшая просрочка:");
var worst = manager.GetWorstLoan();
if (worst != null) Console.WriteLine("  " + worst);

// 7. Удаляем возвращённые
Console.WriteLine("\n7. Удаляем возвращённые:");
manager.RemoveReturned();
Console.WriteLine("  Осталось: " + manager.Loans.Count);

// 8. Должники
Console.WriteLine("\n8. Должники > 10 дней:");
foreach (var name in manager.DebtorNames()) Console.WriteLine("  " + name);

// 9. Захват переменной 
Console.WriteLine("\n9. Захват переменной:");
int limit = 10;
Func<Loan, bool> byRef = l => l.OverdueDays > limit;
limit = 30;
Console.WriteLine("  Просрочка > 30: " + manager.Loans.Count(byRef) + " шт.");

// 10. смена политики
Console.WriteLine("\n10. Смена политики штрафа:");
var testLoan = new Loan { OverdueDays = 12 };
Console.WriteLine("  До: " + manager.FineFor(testLoan));
manager.SetPolicy(days => new Rubles(5 * days));
Console.WriteLine("  После: " + manager.FineFor(testLoan));

// 11. Оплата 
Console.WriteLine("\n11. Оплата:");
var payments = new List<Payment>
{
    new Cash(new Rubles(120)),
    new Card(new Rubles(400), "4421"),
    new Bonus("сотрудник")
};
foreach (var p in payments)
{
    switch (p)
    {
        case Cash c: Console.WriteLine($"  наличными {c.Amount}"); break;
        case Card card: Console.WriteLine($"  картой *{card.LastDigits} {card.Amount}"); break;
        case Bonus b: Console.WriteLine($"  списан: {b.Reason}"); break;
    }
}

// 12. Обобщённый вывод
Console.WriteLine("\n12. Обобщённый вывод контейнеров:");
PrintContainer(manager.Loans);
PrintContainer(KitchenManager.DailyFines);

static void PrintContainer<T>(IEnumerable<T> items)
{
    foreach (var item in items) Console.WriteLine("  " + item);
}

manager.PrintWaitlist();
manager.PrintStock();
Console.WriteLine("\nПрограмма завершена");
    
