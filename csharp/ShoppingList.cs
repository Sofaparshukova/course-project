using System;
using System.Collections.Generic;

namespace Kitchen
{
    public class ShoppingList
    {
        private readonly List<string> _items = new();

        public void Add(string item)
        {
            if (!_items.Contains(item)) _items.Add(item);
        }

        public void Clear() => _items.Clear();

        public void Print()
        {
            if (_items.Count == 0) { Console.WriteLine("  (список покупок пуст)"); return; }
            foreach (var i in _items) Console.WriteLine($"  - {i}");
        }
    }
}