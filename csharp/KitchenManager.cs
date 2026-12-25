using System;
using System.Collections.Generic;
using System.Linq;

namespace Kitchen
{
    public enum UserCategory { eGuest, eChef, eStaff }

    public class KitchenManager
    {
        private static readonly Rubles[] DailyFine =
        {
            new Rubles(10), new Rubles(5), new Rubles(0)
        };

        private readonly List<Loan> _loans = new();
        private readonly LinkedList<string> _waitlist = new();
        private readonly SortedDictionary<string, double> _stock = new()
        {
            { "Молоко", 10.0 }, { "Мясо", 5.0 }, { "Сыр", 2.0 }
        };
        private Func<int, Rubles> _policy;

        private readonly Fridge _fridge = new Fridge(10.0);
        private readonly Cabinet _cabinet = new Cabinet();
        private readonly List<Recipe> _recipes = new();
        private readonly List<SmartDevice> _devices = new();
        private readonly ShoppingList _shopping = new();

        private readonly List<BaseProduct> _products = new();
        private readonly Dictionary<string, User> _users = new();

        public KitchenManager()
        {
            _policy = days => new Rubles(10 * days);
            _devices.Add(new Oven());
            _devices.Add(new CoffeeMachine());
        }

        public Fridge Fridge => _fridge;
        public Cabinet Cabinet => _cabinet;

        public void SetPolicy(Func<int, Rubles> policy) => _policy = policy;
        public Rubles FineFor(Loan loan) => _policy(loan.OverdueDays);
        public void AddLoan(Loan loan) => _loans.Add(loan);
        public IReadOnlyList<Loan> Loans => _loans;

        public void SortByOverdue() => _loans.Sort((a, b) => b.OverdueDays.CompareTo(a.OverdueDays));
        public Loan? FindFirstOverdue() => _loans.FirstOrDefault(l => l.OverdueDays > 0 && !l.Returned);
        public List<Loan> GetOverdueLoans() => _loans.Where(l => l.OverdueDays > 0 && !l.Returned).ToList();
        public List<Rubles> GetAllFines() => _loans.Select(l => _policy(l.OverdueDays)).ToList();
        public bool HasBigDebtor() => _loans.Any(l => l.OverdueDays > 30);
        public Loan? GetWorstLoan() => _loans.MaxBy(l => l.OverdueDays);
        public void RemoveReturned() => _loans.RemoveAll(l => l.Returned);
        public IEnumerable<string> DebtorNames() => _loans.Where(l => l.OverdueDays > 10).Select(l => l.User);

        public static Rubles TotalFines(ReadOnlySpan<Rubles> fines)
        {
            Rubles sum = new Rubles(0);
            foreach (var f in fines) sum += f;
            return sum;
        }

        public void AddToWaitlist(string user) => _waitlist.AddLast(user);
        public void RemoveFromWaitlist(string user) => _waitlist.Remove(user);

        public void PrintWaitlist()
        {
            Console.Write("Очередь на дефицит: ");
            foreach (var u in _waitlist) Console.Write(u + " ");
            Console.WriteLine();
        }

        public void AddStock(string product, double amount)
        {
            if (_stock.ContainsKey(product)) _stock[product] += amount;
            else _stock[product] = amount;
        }

        public void PrintStock()
        {
            Console.WriteLine("Остатки на складе:");
            foreach (var kvp in _stock)
                Console.WriteLine($"  {kvp.Key}: {kvp.Value} кг");
        }

        public static Rubles[] DailyFines => DailyFine;

        public void PrintFridge() => _fridge.Print();
        public void PrintCabinet() => _cabinet.Print();

        public void CheckExpiry()
        {
            int before = _fridge.Count;
            _fridge.CheckExpiry();
            if (before == _fridge.Count)
                Console.WriteLine("  Все продукты в холодильнике свежие");
        }

        public void AddRecipe(Recipe recipe) => _recipes.Add(recipe);

        public void PrintRecipes()
        {
            if (_recipes.Count == 0) { Console.WriteLine("  (рецептов нет)"); return; }
            foreach (var r in _recipes)
            {
                Console.WriteLine($"  {r.Name} ({r.TimeMinutes} мин., техника: {r.DeviceName})");
                Console.Write("    Ингредиенты: ");
                foreach (var (name, amount) in r.Ingredients)
                    Console.Write($"{name} {amount} кг; ");
                Console.WriteLine();
            }
        }

        public void AddUser(User user) => _users[user.Name] = user;

        public void PrintUsers()
        {
            if (_users.Count == 0) { Console.WriteLine("  (пользователей нет)"); return; }
            foreach (var kvp in _users)
                Console.WriteLine($"  {kvp.Key} — {kvp.Value.RoleName}");
        }

        public User? FindUser(string name) => _users.TryGetValue(name, out var u) ? u : null;
        public bool UserExists(string name) => _users.ContainsKey(name);
        public bool CanUser(string name, Permission p) => _users.TryGetValue(name, out var u) && u.Has(p);

        public void GrantPermission(string name, Permission p)
        {
            if (_users.TryGetValue(name, out var u)) u.Grant(p);
        }

        public void RevokePermission(string name, Permission p)
        {
            if (_users.TryGetValue(name, out var u)) u.Revoke(p);
        }

        public bool IssueProduct(string user, string productName, int overdueDays)
        {
            if (!UserExists(user)) { Console.WriteLine($"  Пользователь не найден: {user}"); return false; }
            if (!CanUser(user, Permission.Issue)) { Console.WriteLine($"  У пользователя {user} нет права на выдачу"); return false; }

            if (_products.Any(p => p.Name == productName))
            {
                _loans.Add(new Loan { User = user, Product = productName, OverdueDays = overdueDays, Returned = false });
                Console.WriteLine($"  Выдано: {productName} пользователю {user}");
                return true;
            }
            Console.WriteLine($"  Продукт не найден: {productName}");
            return false;
        }

        public void AddProduct(BaseProduct product) => _products.Add(product);

        public void PrintProducts()
        {
            if (_products.Count == 0) { Console.WriteLine("  (продуктов нет)"); return; }
            foreach (var p in _products) Console.WriteLine($"  {p.Describe()}");
        }

        public bool CookDish(string userName, string recipeName, int deviceIndex = 0)
        {
            var user = FindUser(userName);
            if (user == null) { Console.WriteLine("  Пользователь не найден"); return false; }

            var recipe = _recipes.FirstOrDefault(r => r.Name == recipeName);
            if (recipe == null) { Console.WriteLine("  Рецепт не найден"); return false; }

            if (!recipe.CanCook(_fridge, _cabinet))
            {
                var missing = recipe.MissingIngredients(_fridge, _cabinet);
                Console.WriteLine("  [нехватка продуктов] В хранилищах не хватает:");
                foreach (var m in missing)
                {
                    Console.WriteLine($"    - {m}");
                    _shopping.Add(m);
                }
                return false;
            }

            if (deviceIndex < 0 || deviceIndex >= _devices.Count)
            {
                Console.WriteLine("  Техника не найдена"); return false;
            }

            var device = _devices[deviceIndex];
            if (device.IsBroken)
            {
                Console.WriteLine($"  [неисправность] {device.Describe()} не работает");
                return false;
            }

            device.Start(recipe.TimeMinutes);
            Console.WriteLine($"  Блюдо «{recipe.Name}» готовится...");
            device.Stop();

            foreach (var (name, amount) in recipe.Ingredients)
            {
                if (_fridge.Has(name, amount)) _fridge.Use(name, amount);
                else if (_cabinet.Has(name, amount)) _cabinet.Use(name, amount);
            }

            Console.WriteLine("  Продукты списаны из хранилищ");
            return true;
        }

        public void PrintDevices()
        {
            for (int i = 0; i < _devices.Count; i++)
            {
                Console.WriteLine($"  {i}. {_devices[i].Describe()}{(_devices[i].IsBroken ? " [неисправна]" : "")}");
            }
        }

        public void AddToShopping(string item) => _shopping.Add(item);
        public void PrintShopping() => _shopping.Print();
    }
}