using System;
using System.Collections.Generic;
using System.Linq;

namespace Kitchen
{
    // Категория пользователя для тарифов 
    public enum UserCategory { eGuest, eChef, eStaff }

    public class KitchenManager
    {
        // 1. Массив тарифов. Хранит штраф за день просрочки 
        private static readonly Rubles[] DailyFine =
        {
            new Rubles(10), // гость
            new Rubles(5),  // повар
            new Rubles(0)   // сотрудник (без штрафа)
        };

        // 2.  Основной список выдач продуктов
        private readonly List<Loan> _loans = new();

        // 3. Очередь на дефицитный продукт.
        private readonly LinkedList<string> _waitlist = new();

        // 4. Остатки на складе
        private readonly SortedDictionary<string, double> _stock = new()
        {
            { "Молоко", 10.0 },
            { "Мясо", 5.0 },
            { "Сыр", 2.0 }
        };

        // 5.Хранит поведение расчёта штрафа (политику)
        private Func<int, Rubles> _policy;

        // Конструктор по умолчанию: политика штрафа - 10 руб. в день
        public KitchenManager()
        {
            _policy = days => new Rubles(10 * days);
        }

        // Установить новую политику штрафа
        public void SetPolicy(Func<int, Rubles> policy) => _policy = policy;

        // Рассчитать штраф для выдачи
        public Rubles FineFor(Loan loan) => _policy(loan.OverdueDays);

        // Добавить выдачу в список
        public void AddLoan(Loan loan) => _loans.Add(loan);

        // Получить список выдач 
        public IReadOnlyList<Loan> Loans => _loans;

        // Алгоритмы

        // Сортировка по просрочке (по убыванию)
        public void SortByOverdue()
        {
            _loans.Sort((a, b) => b.OverdueDays.CompareTo(a.OverdueDays));
        }

        // Найти первую просроченную выдачу
        public Loan? FindFirstOverdue()
        {
            return _loans.FirstOrDefault(l => l.OverdueDays > 0 && !l.Returned);
        }

        // Список невозвращённых просрочек 
        public List<Loan> GetOverdueLoans()
        {
            return _loans.Where(l => l.OverdueDays > 0 && !l.Returned).ToList();
        }

        // Штрафы по всем выдачам 
        public List<Rubles> GetAllFines()
        {
            return _loans.Select(l => _policy(l.OverdueDays)).ToList();
        }

        // Есть ли злостный должник (> 30 дней)
        public bool HasBigDebtor()
        {
            return _loans.Any(l => l.OverdueDays > 30);
        }

        // Самая долгая просрочка
        public Loan? GetWorstLoan()
        {
            return _loans.MaxBy(l => l.OverdueDays);
        }

        // Удалить все возвращённые 
        public void RemoveReturned()
        {
            _loans.RemoveAll(l => l.Returned);
        }

        // Ленивый просмотр 
        public IEnumerable<string> DebtorNames()
        {
            return _loans
                .Where(l => l.OverdueDays > 10)
                .Select(l => l.User);
        }

        // Сумма штрафов для любого диапазона 
        public static Rubles TotalFines(ReadOnlySpan<Rubles> fines)
        {
            Rubles sum = new Rubles(0);
            foreach (var f in fines) sum += f;
            return sum;
        }

        // Очередь
        public void AddToWaitlist(string user) => _waitlist.AddLast(user);
        public void RemoveFromWaitlist(string user) => _waitlist.Remove(user);

        public void PrintWaitlist()
        {
            Console.Write("Очередь на дефицит: ");
            foreach (var u in _waitlist) Console.Write(u + " ");
            Console.WriteLine();
        }

        //  Остатки
        public void AddStock(string product, double amount)
        {
            if (_stock.ContainsKey(product))
                _stock[product] += amount;
            else
                _stock[product] = amount;
        }

        public void PrintStock()
        {
            Console.WriteLine("Остатки на складе:");
            foreach (var kvp in _stock)
            {
                Console.WriteLine($"  {kvp.Key}: {kvp.Value} кг");
            }
        }

        // Доступ к массиву тарифов 
        public static Rubles[] DailyFines => DailyFine;
    }
}