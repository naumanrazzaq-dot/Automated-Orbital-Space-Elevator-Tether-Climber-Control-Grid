#include <iostream>
#include <string>
#include <iomanip>
#include <exception>

using namespace std;

class TetherTensionException : public exception {
private:
    string warningMessage;

public:
    TetherTensionException(string msg) : warningMessage(msg) {}

    const char* what() const noexcept override {
        return warningMessage.c_str();
    }
};

template <typename T>
class SensorHistory {
private:
    T samples[3];
    int index;

public:
    SensorHistory() : index(0) {}

    void record(T value) {
        if (index < 3) {
            samples[index++] = value;
        }
    }

    T calculateAverage() const {
        T total = 0;
        for (int i = 0; i < index; i++) {
            total += samples[i];
        }
        return index > 0 ? total / index : 0;
    }
};

class GroundAnchorStation {
private:
    string platformName;
    double oceanLatitude;

public:
    GroundAnchorStation(string name, double lat) : platformName(name), oceanLatitude(lat) {}

    void reportAnchorLink() const {
        cout << "Tethered to Marine Anchor [" << platformName << "] at Lat: "
             << fixed << setprecision(2) << oceanLatitude << " deg." << endl;
    }
};

class LaserPowerBeamer {
private:
    double beamOutputMW;

public:
    LaserPowerBeamer(double output) : beamOutputMW(output) {}

    void verifyPowerTransmission() const {
        if (beamOutputMW < 50.0) {
            throw TetherTensionException("POWER DROP FAULT: Ground laser beam fell below 50 MW threshold.");
        }
        cout << "Photovoltaic receiver locked onto " << beamOutputMW << " MW ground laser." << endl;
    }
};

class OrbitalElevatorUnit {
protected:
    string climberID;
    bool ascending;

public:
    static int activeClimbers;

    OrbitalElevatorUnit(string id) : climberID(id), ascending(true) {
        activeClimbers++;
    }

    virtual ~OrbitalElevatorUnit() {
        activeClimbers--;
    }

    virtual void executeAscentTelemetry() = 0;

    friend ostream& operator<<(ostream& out, const OrbitalElevatorUnit& unit) {
        out << "[Climber: " << unit.climberID << " | Vector: " << (unit.ascending ? "ASCENDING" : "HOLDING") << "]";
        return out;
    }
};

int OrbitalElevatorUnit::activeClimbers = 0;

class CarbonRibbonModule : virtual public OrbitalElevatorUnit {
protected:
    double ribbonTensionGPa;

public:
    CarbonRibbonModule(string id, double tension) : OrbitalElevatorUnit(id), ribbonTensionGPa(tension) {}

    void checkRibbonStress() {
        if (ribbonTensionGPa > 95.0) {
            throw TetherTensionException("STRUCTURAL OVERLOAD: Carbon nanotube tether exceeded 95 GPa limit.");
        }
        cout << "Nanotube ribbon [" << climberID << "] tensile load: " << ribbonTensionGPa << " GPa." << endl;
    }
};

class MagneticGripperModule : virtual public OrbitalElevatorUnit {
protected:
    double climbVelocityKmh;

public:
    MagneticGripperModule(string id, double velocity) : OrbitalElevatorUnit(id), climbVelocityKmh(velocity) {}

    void checkTractionDrive() {
        cout << "Magnetic rollers [" << climberID << "] climbing at " << climbVelocityKmh << " km/h." << endl;
    }
};

class GeoStationaryClimber : public CarbonRibbonModule, public MagneticGripperModule {
private:
    LaserPowerBeamer powerSystem;
    GroundAnchorStation* anchorBase;
    SensorHistory<double> altitudeLogKm;
    double cargoPayloadTons;

public:
    GeoStationaryClimber(string id, double tension, double velocity, double laserMW, GroundAnchorStation* anchor, double altitude, double payload)
        : OrbitalElevatorUnit(id),
          CarbonRibbonModule(id, tension),
          MagneticGripperModule(id, velocity),
          powerSystem(laserMW),
          anchorBase(anchor),
          cargoPayloadTons(payload) {
        altitudeLogKm.record(altitude - 150.0);
        altitudeLogKm.record(altitude - 75.0);
        altitudeLogKm.record(altitude);
    }

    ~GeoStationaryClimber() {
        cout << "Climber " << climberID << " docked at geostationary counterweight station." << endl;
    }

    double operator+(const GeoStationaryClimber& other) const {
        return this->cargoPayloadTons + other.cargoPayloadTons;
    }

    void executeAscentTelemetry() override {
        cout << "\n--- Space Elevator Climber Report: " << *this << " ---" << endl;
        if (anchorBase != nullptr) {
            anchorBase->reportAnchorLink();
        }
        powerSystem.verifyPowerTransmission();
        checkRibbonStress();
        checkTractionDrive();
        cout << "Average Orbit Altitude: " << fixed << setprecision(1) << altitudeLogKm.calculateAverage() << " km" << endl;
        cout << "Cargo Payload Mass: " << cargoPayloadTons << " Tons" << endl;
    }
};

int main() {
    GroundAnchorStation pacificAnchor("EQUATOR-PLATFORM-01", 0.05);

    GeoStationaryClimber* climberOne = new GeoStationaryClimber("CLIMBER-APEX-01", 68.4, 210.0, 85.0, &pacificAnchor, 14500.0, 22.5);
    GeoStationaryClimber* climberTwo = new GeoStationaryClimber("CLIMBER-APEX-02", 102.0, 195.0, 80.0, &pacificAnchor, 28000.0, 18.0);

    OrbitalElevatorUnit* tetherFleet[2] = { climberOne, climberTwo };

    for (int i = 0; i < 2; i++) {
        try {
            tetherFleet[i]->executeAscentTelemetry();
        } catch (const TetherTensionException& e) {
            cout << "EXCEPTION CAUGHT -> " << e.what() << endl;
        }
    }

    double totalOrbitCargo = *climberOne + *climberTwo;
    cout << "\nTotal Combined Fleet Cargo to Orbit: " << totalOrbitCargo << " Tons" << endl;

    cout << "\nActive Space Elevator Climbers: " << OrbitalElevatorUnit::activeClimbers << endl;

    for (int i = 0; i < 2; i++) {
        delete tetherFleet[i];
    }

    cout << "Active Climbers After Docking: " << OrbitalElevatorUnit::activeClimbers << endl;

    return 0;
}
