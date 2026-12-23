#pragma once
#include <string>
#include <iostream>
#include <stdexcept>

namespace kitchen {

class SmartDevice {
protected:
    std::string m_name;
    bool m_broken{ false };
    bool m_running{ false };

public:
    SmartDevice(std::string name) : m_name{ std::move(name) } {}
    virtual ~SmartDevice() = default;

    void SetBroken(bool broken) { m_broken = broken; }

    void Start(int minutes) {
        if (m_broken) throw std::runtime_error("Техника неисправна: " + m_name);
        m_running = true;
        std::cout << "  " << m_name << " запущена на " << minutes << " мин.\n";
    }

    void Stop() { m_running = false; }
    bool IsBroken() const { return m_broken; }
    virtual std::string Describe() const { return m_name; }
};

class Oven : public SmartDevice {
public:
    Oven() : SmartDevice("Духовка") {}
};

class CoffeeMachine : public SmartDevice {
public:
    CoffeeMachine() : SmartDevice("Кофеварка") {}
};

} // namespace kitchen