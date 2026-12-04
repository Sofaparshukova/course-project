using System;
using System.Collections.Generic;

namespace Kitchen
{
    // Обобщенный класс с ограничением
    public class KitchenCatalog<T> where T : IConsumable
    {
        private readonly List<T> _items = new();
        public string Name { get; }

        public KitchenCatalog(string name)
        {
            Name = name;
        }

        // Обычный метод
        public void Add(T item)
        {
            _items.Add(item);
        }

        public int Size => _items.Count;

        public T this[int index] => _items[index];

        // Обобщенный метод внутри класса
        public void TakeAll<U>(KitchenCatalog<U> other) where U : T
        {
            for (int i = 0; i < other.Size; i++)
            {
                _items.Add(other[i]); // Перекладываем объекты
            }
            
        }
    }
}