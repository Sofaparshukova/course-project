using System;

namespace Kitchen
{

    public readonly struct Rubles : IEquatable<Rubles>, IComparable<Rubles>
    {
        public long Kopecks { get; }

        public Rubles(long kopecks)
        {
            Kopecks = kopecks;
        }

        public Rubles(long rubles, int kopecks) : this(rubles * 100 + kopecks) { }

        // 1. Перегрузка арифметического оператора +
        public static Rubles operator +(Rubles left, Rubles right)
            => new Rubles(left.Kopecks + right.Kopecks);

        // 2. Перегрузка арифметического оператора *
        public static Rubles operator *(Rubles price, int count)
            => new Rubles(price.Kopecks * count);

        // Для симметрии
        public static Rubles operator *(int count, Rubles price)
            => price * count;

        // 3. Перегрузка == и != 
        public static bool operator ==(Rubles left, Rubles right)
            => left.Kopecks == right.Kopecks;

        public static bool operator !=(Rubles left, Rubles right)
            => !(left == right);

        // 4. Перегрузка < и > 
        public static bool operator <(Rubles left, Rubles right)
            => left.Kopecks < right.Kopecks;

        public static bool operator >(Rubles left, Rubles right)
            => left.Kopecks > right.Kopecks;

        // Реализация 
        public bool Equals(Rubles other) => this == other;
        public override bool Equals(object? obj) => obj is Rubles other && Equals(other);
        public override int GetHashCode() => Kopecks.GetHashCode();
        public int CompareTo(Rubles other) => Kopecks.CompareTo(other.Kopecks);

        // Вывод 
        public override string ToString() => $"{Kopecks / 100},{Kopecks % 100:D2} руб.";
    }
}