namespace Kitchen
{
    // Простая структура: кто получил продукт, какой, сколько дней просрочки
    public class Loan
    {
        public string User { get; set; } = "";
        public string Product { get; set; } = "";
        public int OverdueDays { get; set; } = 0;
        public bool Returned { get; set; } = false;

        public override string ToString()
        {
            return $"{User} — {Product} {(Returned ? "[возвращено]" : "[на руках]")}, просрочка: {OverdueDays} дн.";
        }
    }
}