using System;
using System.Numerics; 

namespace Kitchen
{
    public static class MoneyUtils
    {
        // Обобщенный метод с ограничением на числовые типы
        public static double Percent<T>(T part, T whole) where T : INumber<T>
        {
            if (whole == T.Zero)
                throw new DivideByZeroException("Percent: whole == 0");

            // Приводим к double для деления
            double dPart = double.CreateChecked(part);
            double dWhole = double.CreateChecked(whole);

            return 100.0 * dPart / dWhole;
        }
    }
}