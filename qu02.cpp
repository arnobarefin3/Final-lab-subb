#include <iostream>
#include <string>

using namespace std;

class Device {
protected:
    string deviceCode;

public:
    explicit Device(string code = "DEV-000") : deviceCode(std::move(code)) {}

    virtual void showDetails() const {
        cout << "Device Code: " << deviceCode << "\n";
    }

    virtual ~Device() = default;
};

class SecurityDevice : virtual public Device {
protected:
    bool alarmArmed;

public:
    SecurityDevice(const string& code, bool armed) : Device(code), alarmArmed(armed) {}
};

class EnvironmentalDevice : virtual public Device {
protected:
    double targetTemp;

public:
    EnvironmentalDevice(const string& code, double temp) : Device(code), targetTemp(temp) {}
};

class SmartHomeController : public SecurityDevice, public EnvironmentalDevice {
private:
    string zoneName;

public:
    SmartHomeController(const string& code, bool armed, double temp, string zone)
        : Device(code),
          SecurityDevice(code, armed),
          EnvironmentalDevice(code, temp),
          zoneName(std::move(zone)) {}

    void showDetails() const override {
        cout << "[Smart Home Controller]\n"
             << "  Device Code: " << deviceCode << "\n"
             << "  Zone:        " << zoneName << "\n"
             << "  Alarm Armed: " << (alarmArmed ? "Yes" : "No") << "\n"
             << "  Target Temp: " << targetTemp << " C\n";
    }
};

int main() {
    SmartHomeController hub("SHC-901", true, 22.5, "Main Residence");

    Device* devicePtr = &hub;
    devicePtr->showDetails();

    return 0;
}