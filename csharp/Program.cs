using Kitchen;

Console.OutputEncoding = System.Text.Encoding.UTF8;
var manager = new KitchenManager();

var milk = new DairyProduct("Молоко", 2.0, "3.2%");
milk.SetExpiryDays(5);
manager.Fridge.Add(milk);

var beef = new MeatProduct("Говядина", 1.5, "Россия");
beef.SetExpiryDays(3);
manager.Fridge.Add(beef);

var kefir = new KefirProduct("Кефир", 1.0);
kefir.SetExpiryDays(7);
manager.Fridge.Add(kefir);

var flour = new FlourProduct("Мука", 1.0);
manager.Cabinet.Add(flour);

var coffee = new CoffeeProduct("Кофе", 0.5);
manager.Cabinet.Add(coffee);

manager.AddRecipe(new Recipe("Блины",
    new List<(string, double)> { ("Молоко", 0.5), ("Мука", 0.3) }, 20, "Духовка"));
manager.AddRecipe(new Recipe("Кофе",
    new List<(string, double)> { ("Кофе", 0.02) }, 5, "Кофеварка"));

manager.AddUser(new User("Иванов", Role.Guest));
manager.AddUser(new User("Петров", Role.Chef));
manager.AddUser(new User("Сидоров", Role.Staff));

while (true)
{
    Console.WriteLine("\n===== УМНАЯ КУХНЯ =====");
    Console.WriteLine("1. Показать холодильник");
    Console.WriteLine("2. Проверить сроки годности");
    Console.WriteLine("3. Добавить продукт");
    Console.WriteLine("4. Показать рецепты");
    Console.WriteLine("5. Приготовить блюдо");
    Console.WriteLine("6. Показать технику");
    Console.WriteLine("7. Показать пользователей");
    Console.WriteLine("8. Создать пользователя");
    Console.WriteLine("9. Показать список покупок");
    Console.WriteLine("10. Показать шкаф");
    Console.WriteLine("11. Выход");
    Console.Write("Выбор: ");
    var choice = Console.ReadLine();

    switch (choice)
    {
        case "1": manager.PrintFridge(); break;
        case "2": manager.CheckExpiry(); break;
        case "3":
            Console.Write("Тип (1-молочный, 2-мясной, 3-кефир, 4-мука, 5-кофе): ");
            var type = Console.ReadLine();
            Console.Write("Название: "); var name = Console.ReadLine()!;
            Console.Write("Количество: ");
            double qty = double.Parse(Console.ReadLine()!.Replace('.', ','),
                System.Globalization.CultureInfo.GetCultureInfo("ru-RU"));
            Console.Write("Срок (дней): "); int expiry = int.Parse(Console.ReadLine()!);

            if (type == "1")
            {
                Console.Write("Жирность: ");
                var p = new DairyProduct(name, qty, Console.ReadLine()!);
                p.SetExpiryDays(expiry);
                manager.Fridge.Add(p);
            }
            else if (type == "2")
            {
                Console.Write("Происхождение: ");
                var p = new MeatProduct(name, qty, Console.ReadLine()!);
                p.SetExpiryDays(expiry);
                manager.Fridge.Add(p);
            }
            else if (type == "3")
            {
                var p = new KefirProduct(name, qty);
                p.SetExpiryDays(expiry);
                manager.Fridge.Add(p);
            }
            else if (type == "4")
            {
                var p = new FlourProduct(name, qty);
                manager.Cabinet.Add(p);
            }
            else
            {
                var p = new CoffeeProduct(name, qty);
                manager.Cabinet.Add(p);
            }
            break;
        case "4": manager.PrintRecipes(); break;
        case "5":
            Console.Write("Пользователь: "); var user = Console.ReadLine()!;
            Console.Write("Рецепт: "); var recipe = Console.ReadLine()!;
            Console.Write("Техника (0-духовка, 1-кофеварка): "); int dev = int.Parse(Console.ReadLine()!);
            manager.CookDish(user, recipe, dev);
            break;
        case "6": manager.PrintDevices(); break;
        case "7": manager.PrintUsers(); break;
        case "8":
            Console.Write("Имя: "); var uname = Console.ReadLine()!;
            Console.Write("Роль (1-гость, 2-повар, 3-сотрудник, 4-кладовщик): ");
            var r = int.Parse(Console.ReadLine()!);
            var role = r switch { 2 => Role.Chef, 3 => Role.Staff, 4 => Role.Storekeeper, _ => Role.Guest };
            manager.AddUser(new User(uname, role));
            break;
        case "9": manager.PrintShopping(); break;
        case "10": manager.PrintCabinet(); break;
        case "11": return;
        default: Console.WriteLine("  Неверный выбор"); break;
    }
}