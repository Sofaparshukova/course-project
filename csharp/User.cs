using System.Collections.Generic;

namespace Kitchen
{
    public enum Role { Guest, Chef, Staff, Storekeeper }
    public enum Permission { Issue, Return, SeeDebts, ManageUsers }

    public class User
    {
        public string Name { get; }
        public Role Role { get; }
        private readonly HashSet<Permission> _permissions = new();

        public User(string name, Role role)
        {
            Name = name;
            Role = role;

            switch (role)
            {
                case Role.Guest: _permissions.Add(Permission.Issue); break;
                case Role.Chef:
                    _permissions.Add(Permission.Issue);
                    _permissions.Add(Permission.Return);
                    break;
                case Role.Staff:
                    _permissions.Add(Permission.Issue);
                    _permissions.Add(Permission.Return);
                    _permissions.Add(Permission.SeeDebts);
                    _permissions.Add(Permission.ManageUsers);
                    break;
                case Role.Storekeeper:
                    _permissions.Add(Permission.Issue);
                    _permissions.Add(Permission.SeeDebts);
                    break;
            }
        }

        public bool Has(Permission p) => _permissions.Contains(p);
        public void Grant(Permission p) => _permissions.Add(p);
        public void Revoke(Permission p) => _permissions.Remove(p);

        public string RoleName => Role switch
        {
            Role.Guest => "гость",
            Role.Chef => "повар",
            Role.Staff => "сотрудник",
            Role.Storekeeper => "кладовщик",
            _ => "?"
        };
    }
}