namespace Kitchen
{
    public abstract record Payment;
    public record Cash(Rubles Amount) : Payment;
    public record Card(Rubles Amount, string LastDigits) : Payment;
    public record Bonus(string Reason) : Payment;
}