using System;
using System.Collections.Generic;

namespace Kitchen
{
    public interface IStorage
    {
        void Add(BaseProduct product);
        bool Has(string name, double amount);
        void Use(string name, double amount);
        void Print();
        int Count { get; }
        void CheckExpiry();
    }

    public class Fridge : IStorage
    {
        private double _capacity;
        private double _used = 0.0;
        private readonly List<BaseProduct> _products = new();

        public Fridge(double capacity) => _capacity = capacity;
        public int Count => _products.Count;

        public void Add(BaseProduct product)
        {
            if (_used + product.Quantity > _capacity)
                throw new InvalidOperationException("Холодильник переполнен");
            _used += product.Quantity;
            _products.Add(product);
        }

        public bool Has(string name, double amount)
        {
            foreach (var p in _products)
                if (p.Name == name && p.Quantity >= amount) return true;
            return false;
        }

        public void Use(string name, double amount)
        {
            foreach (var p in _products)
            {
                if (p.Name == name && p.Quantity >= amount)
                {
                    p.Use(amount);
                    _used -= amount;
                    return;
                }
            }
        }

        public void CheckExpiry()
        {
            for (int i = _products.Count - 1; i >= 0; i--)
            {
                if (_products[i].IsExpired)
                {
                    Console.WriteLine($"  [просрочен] {_products[i].Name} — удалён");
                    _used -= _products[i].Quantity;
                    _products.RemoveAt(i);
                }
            }
        }

        public void Print()
        {
            if (_products.Count == 0) { Console.WriteLine("  (холодильник пуст)"); return; }
            foreach (var p in _products) Console.WriteLine($"  {p.Describe()}");
            Console.WriteLine($"  Занято: {_used} / {_capacity} кг");
        }
    }

    public class Cabinet : IStorage
    {
        private readonly List<BaseProduct> _products = new();
        public int Count => _products.Count;

        public void Add(BaseProduct product) => _products.Add(product);

        public bool Has(string name, double amount)
        {
            foreach (var p in _products)
                if (p.Name == name && p.Quantity >= amount) return true;
            return false;
        }

        public void Use(string name, double amount)
        {
            foreach (var p in _products)
            {
                if (p.Name == name && p.Quantity >= amount)
                {
                    p.Use(amount);
                    return;
                }
            }
        }

        public void CheckExpiry() { }

        public void Print()
        {
            if (_products.Count == 0) { Console.WriteLine("  (шкаф пуст)"); return; }
            foreach (var p in _products) Console.WriteLine($"  {p.Describe()}");
        }
    }
}