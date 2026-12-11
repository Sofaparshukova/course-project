using System;
using System.Collections.Generic;
using Kitchen;

class Program
{
    // 1. Поиск по имени
    static BaseProduct? FindProduct(List<BaseProduct> products, string name)
    {
        return products.Find(p => p.Name == name);
    }

    // 2. Поиск по ID
    static BaseProduct? FindProduct(List<BaseProduct> products, int id)
    {
        return products.Find(p => p.Id == id);
    }

    static void Main()
    {
        Console.OutputEncoding = System.Text.Encoding.UTF8;
        Console.WriteLine(" ЛАБА 6. Часть 2 - Статический полиморфизм (C#)\n");

        // 1.  ПЕРЕГРУЗКА МЕТОДОВ
        Console.WriteLine("1. Перегрузка методов (поиск)");
        var products = new List<BaseProduct>
        {
            new DairyProduct("Молоко", 2.0, "3.2%"),
            new MeatProduct("Говядина", 1.5, "Россия")
        };

        Console.WriteLine($"  Поиск по имени 'Говядина': {FindProduct(products, "Говядина")?.Name}");
        Console.WriteLine($"  Поиск по ID 1: {FindProduct(products, 1)?.Name}");


        // 2. ПЕРЕГРУЗКА ОПЕРАТОРОВ
        Console.WriteLine("\n 2. Перегрузка операторов");
        var fine = new Rubles(10);         // 10 руб.
        var deposit = new Rubles(250, 50); // 250 руб. 50 коп.
        var total = fine * 12 + deposit;

        Console.WriteLine($"  Итог: {total}");
        Console.WriteLine($"  fine < deposit: {fine < deposit}");
        Console.WriteLine($"  fine == Rubles(10): {fine == new Rubles(10)}");


        // 3. ОБОБЩЕННЫЙ МЕТОД С ОГРАНИЧЕНИЕМ
        Console.WriteLine("\n3. Обобщенный метод Percent");
        Console.WriteLine($"  Percent(3, 12) = {MoneyUtils.Percent(3, 12)}%");
        Console.WriteLine($"  Percent(1.5, 6.0) = {MoneyUtils.Percent(1.5, 6.0)}%");

        // 4.ОБОБЩЕННЫЙ КЛАСС С ОГРАНИЧЕНИЕМ
       Console.WriteLine("\n 4. Обобщенный класс");
        var dairyCatalog = new KitchenCatalog<DairyProduct>("Молочный отдел");
        dairyCatalog.Add(new DairyProduct("Сыр", 0.5, "45%"));
        dairyCatalog.Add(new DairyProduct("Кефир", 1.0, "1%"));

        Console.WriteLine($"  В молочном отделе: {dairyCatalog.Size} шт.");
        Console.WriteLine($"  Первый элемент: {dairyCatalog[0].Describe()}");

        // Обобщенный метод внутри класса
        var generalCatalog = new KitchenCatalog<IConsumable>("Общий склад");
      
       

        Console.WriteLine("\nПрограмма завершена");
    }
}