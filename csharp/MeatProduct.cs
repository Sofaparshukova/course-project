using System;

namespace Kitchen
{
    public sealed class MeatProduct : BaseProduct
    {
        public string Origin { get; }

        public MeatProduct(string name, double quantity, string origin)
            : base(name, quantity)
        {
            Origin = origin;
            Console.WriteLine($"MeatProduct(): {Name}");
        }

        public new string GetKind() => "мясной продукт";

        public override int ShelfLifeDays => 3;

        public override string Describe()
            => $"Мясо «{Name}» из {Origin}, срок хранения {ShelfLifeDays} дн.";

        public override BaseProduct Clone() => (MeatProduct)MemberwiseClone();
    }
}