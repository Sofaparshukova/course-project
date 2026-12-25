using System;
using System.Collections.Generic;

namespace Kitchen
{
    public class Recipe
    {
        public string Name { get; }
        public List<(string Name, double Amount)> Ingredients { get; }
        public int TimeMinutes { get; }
        public string DeviceName { get; }

        public Recipe(string name, List<(string, double)> ingredients, int time, string deviceName)
        {
            Name = name;
            Ingredients = ingredients;
            TimeMinutes = time;
            DeviceName = deviceName;
        }

        public bool CanCook(IStorage fridge, IStorage cabinet)
        {
            foreach (var (name, amount) in Ingredients)
                if (!fridge.Has(name, amount) && !cabinet.Has(name, amount)) return false;
            return true;
        }

        public List<string> MissingIngredients(IStorage fridge, IStorage cabinet)
        {
            var missing = new List<string>();
            foreach (var (name, amount) in Ingredients)
                if (!fridge.Has(name, amount) && !cabinet.Has(name, amount)) missing.Add(name);
            return missing;
        }
    }
}