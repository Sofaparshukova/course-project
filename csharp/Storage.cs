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
}