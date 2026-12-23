#pragma once
#include <string>
#include <set>

namespace kitchen {

enum class Role { eGuest, eChef, eStaff, eStorekeeper };
enum class Permission { eIssue, eReturn, eSeeDebts, eManageUsers };

class User {
private:
    std::string m_name;
    Role m_role;
    std::set<Permission> m_permissions;

public:
    User() = default;

    User(std::string name, Role role)
        : m_name{ std::move(name) }, m_role{ role }
    {
        switch (role) {
            case Role::eGuest:       m_permissions = { Permission::eIssue }; break;
            case Role::eChef:        m_permissions = { Permission::eIssue, Permission::eReturn }; break;
            case Role::eStaff:       m_permissions = { Permission::eIssue, Permission::eReturn,
                                                        Permission::eSeeDebts, Permission::eManageUsers }; break;
            case Role::eStorekeeper: m_permissions = { Permission::eIssue, Permission::eSeeDebts }; break;
        }
    }

    const std::string& Name() const { return m_name; }
    Role GetRole() const { return m_role; }

    bool Has(Permission p) const { return m_permissions.count(p) > 0; }
    void Grant(Permission p) { m_permissions.insert(p); }
    void Revoke(Permission p) { m_permissions.erase(p); }

    std::string RoleName() const {
        switch (m_role) {
            case Role::eGuest:       return "гость";
            case Role::eChef:        return "повар";
            case Role::eStaff:       return "сотрудник";
            case Role::eStorekeeper: return "кладовщик";
        }
        return "?";
    }
};

} // namespace kitchen