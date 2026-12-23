using System;

namespace Kitchen
{
    public abstract class SmartDevice
    {
        protected string _name;
        protected bool _broken = false;
        protected bool _running = false;

        protected SmartDevice(string name) => _name = name;

        public void SetBroken(bool broken) => _broken = broken;

        public void Start(int minutes)
        {
            if (_broken) throw new InvalidOperationException($"Техника неисправна: {_name}");
            _running = true;
            Console.WriteLine($"  {_name} запущена на {minutes} мин.");
        }

        public void Stop() => _running = false;
        public bool IsBroken => _broken;
        public virtual string Describe() => _name;
    }

    public class Oven : SmartDevice
    {
        public Oven() : base("Духовка") { }
    }

    public class CoffeeMachine : SmartDevice
    {
        public CoffeeMachine() : base("Кофеварка") { }
    }
}