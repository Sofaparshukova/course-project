using System;

namespace Kitchen
{
    public abstract class BaseProduct : IComparable<BaseProduct>
    {
        private static int _lastId = 0;

        public int Id { get; }
        public string Name { get; }
        public double Quantity { get; set; }

        private int _expiryDays = 0;
        public int ExpiryDays => _expiryDays;
        public void SetExpiryDays(int days) => _expiryDays = days;
        public bool IsExpired => _expiryDays <= 0;

        public void Use(double amount) => Quantity -= amount;

        protected string Header => $"{Name} (id={Id})";

        protected BaseProduct(string name, double quantity)
        {
            if (quantity < 0)
                throw new ArgumentException("количество не может быть отрицательным", nameof(quantity));

            Id = NextId();
            Name = name;
            Quantity = quantity;
            Console.WriteLine($"BaseProduct(): {Name} (id={Id})");
        }

        public static int NextId() => ++_lastId;
        public static int GetTotalCount() => _lastId;

        public string GetKind() => "продукт";

        public abstract int ShelfLifeDays { get; }
        public virtual string Describe() => $"{Header}, срок хранения {ShelfLifeDays} дн.";
        public abstract BaseProduct Clone();

        public int CompareTo(BaseProduct? other)
            => string.Compare(Name, other?.Name, StringComparison.CurrentCulture);

        public override bool Equals(object? obj)
            => obj is BaseProduct other && Id == other.Id && Name == other.Name;

        public override int GetHashCode() => HashCode.Combine(Id, Name);

        protected BaseProduct ShallowCopy() => (BaseProduct)MemberwiseClone();
    }

    public class FlourProduct : BaseProduct
    {
        public FlourProduct(string name, double quantity) : base(name, quantity) { }
        public override int ShelfLifeDays => 180;
        public override string Describe() => base.Describe() + ", мука (шкаф)";
        public override BaseProduct Clone() => (FlourProduct)MemberwiseClone();
    }

    public class CoffeeProduct : BaseProduct
    {
        public CoffeeProduct(string name, double quantity) : base(name, quantity) { }
        public override int ShelfLifeDays => 365;
        public override string Describe() => base.Describe() + ", кофе (шкаф)";
        public override BaseProduct Clone() => (CoffeeProduct)MemberwiseClone();
    }
}