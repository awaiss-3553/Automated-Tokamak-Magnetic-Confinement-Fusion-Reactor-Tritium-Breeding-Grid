#include <iostream>
#include <string>
#include <iomanip>
#include <exception>

using namespace std;

class PlasmaDisruptionException : public exception {
private:
    string faultAlert;

public:
    PlasmaDisruptionException(string alert) : faultAlert(alert) {}

    const char* what() const noexcept override {
        return faultAlert.c_str();
    }
};

template <typename T>
class PlasmaFluxBuffer {
private:
    T readings[3];
    int count;

public:
    PlasmaFluxBuffer() : count(0) {}

    void logReading(T val) {
        if (count < 3) {
            readings[count++] = val;
        }
    }

    T getAverage() const {
        T total = 0;
        for (int i = 0; i < count; i++) {
            total += readings[i];
        }
        return count > 0 ? total / count : 0;
    }
};

class NationalGridSubstation {
private:
    string substationCode;
    double gridFrequencyHz;

public:
    NationalGridSubstation(string code, double freq)
        : substationCode(code), gridFrequencyHz(freq) {}

    void reportGridSync() const {
        cout << "Synchronized with Power Substation [" << substationCode << "] at "
             << fixed << setprecision(2) << gridFrequencyHz << " Hz." << endl;
    }
};

class SuperconductingToroidalCoil {
private:
    double coilTempKelvin;

public:
    SuperconductingToroidalCoil(double temp) : coilTempKelvin(temp) {}

    void verifyCryoMagnets() const {
        if (coilTempKelvin > 4.5) {
            throw PlasmaDisruptionException("MAGNET QUENCH ALERT: Toroidal Nb3Sn coils exceeded 4.5 K cryo limit.");
        }
        cout << "Toroidal superconducting magnets locked at " << fixed << setprecision(2)
             << coilTempKelvin << " K." << endl;
    }
};

class FusionReactorCore {
protected:
    string reactorID;
    bool plasmaConfined;

public:
    static int activeReactors;

    FusionReactorCore(string id) : reactorID(id), plasmaConfined(true) {
        activeReactors++;
    }

    virtual ~FusionReactorCore() {
        activeReactors--;
    }

    virtual void executePlasmaBurn() = 0;

    friend class ReactorSafetyCommissioner;

    friend ostream& operator<<(ostream& out, const FusionReactorCore& core) {
        out << "[Tokamak: " << core.reactorID << " | Plasma: " << (core.plasmaConfined ? "CONFINED" : "QUENCHED") << "]";
        return out;
    }
};

int FusionReactorCore::activeReactors = 0;

class NeutralBeamInjectorModule : virtual public FusionReactorCore {
protected:
    double coreTempMillionKelvin;

public:
    NeutralBeamInjectorModule(string id, double tempMK)
        : FusionReactorCore(id), coreTempMillionKelvin(tempMK) {}

    void verifyIgnitionThermal() {
        if (coreTempMillionKelvin < 100.0) {
            throw PlasmaDisruptionException("IGNITION LOSS: Core plasma dropped below 100 Million Kelvin threshold.");
        }
        cout << "Neutral beam heating [" << reactorID << "] sustaining plasma at " << coreTempMillionKelvin << " MK." << endl;
    }
};

class LithiumBlanketModule : virtual public FusionReactorCore {
protected:
    double tritiumBreedingRatio;

public:
    LithiumBlanketModule(string id, double tbr)
        : FusionReactorCore(id), tritiumBreedingRatio(tbr) {}

    void checkTritiumBreeding() {
        if (tritiumBreedingRatio < 1.05) {
            throw PlasmaDisruptionException("FUEL DEFICIT FAULT: Tritium breeding ratio fell below 1.05 self-sufficiency.");
        }
        cout << "Liquid lithium blanket [" << reactorID << "] breeding ratio: " << tritiumBreedingRatio << "." << endl;
    }
};

class MagneticTokamakPlant : public NeutralBeamInjectorModule, public LithiumBlanketModule {
private:
    SuperconductingToroidalCoil toroidalMagnets;
    NationalGridSubstation* gridLink;
    PlasmaFluxBuffer<double> neutronFluxLog;
    double netElectricOutputMW;

public:
    MagneticTokamakPlant(string id, double plasmaMK, double tbr, double magnetK, NationalGridSubstation* substation, double outputMW)
        : FusionReactorCore(id),
          NeutralBeamInjectorModule(id, plasmaMK),
          LithiumBlanketModule(id, tbr),
          toroidalMagnets(magnetK),
          gridLink(substation),
          netElectricOutputMW(outputMW) {
        neutronFluxLog.logReading(2.15);
        neutronFluxLog.logReading(2.24);
        neutronFluxLog.logReading(2.21);
    }

    ~MagneticTokamakPlant() {
        cout << "Reactor " << reactorID << " deuterium-tritium valves sealed and divertor cooled." << endl;
    }

    double operator+(const MagneticTokamakPlant& other) const {
        return this->netElectricOutputMW + other.netElectricOutputMW;
    }

    void executePlasmaBurn() override {
        cout << "\n--- Tokamak Fusion Reactor Telemetry: " << *this << " ---" << endl;
        if (gridLink != nullptr) {
            gridLink->reportGridSync();
        }
        toroidalMagnets.verifyCryoMagnets();
        verifyIgnitionThermal();
        checkTritiumBreeding();
        cout << "Mean First-Wall Neutron Flux: " << fixed << setprecision(2) << neutronFluxLog.getAverage() << " MW/m2" << endl;
        cout << "Net Grid Output: " << setprecision(1) << netElectricOutputMW << " MW" << endl;
    }
};

class ReactorSafetyCommissioner {
public:
    void injectNeonKillerPellet(FusionReactorCore& core) {
        core.plasmaConfined = false;
        cout << "Safety Commissioner Override -> Shattered neon pellet injection quenched " << core.reactorID << endl;
    }
};

int main() {
    NationalGridSubstation europeanGrid("HVDC-CADARACHE-01", 50.00);

    MagneticTokamakPlant* tokamakAlpha = new MagneticTokamakPlant("ITER-DEMO-A", 150.0, 1.14, 4.10, &europeanGrid, 520.0);
    MagneticTokamakPlant* tokamakBeta = new MagneticTokamakPlant("ITER-DEMO-B", 142.0, 1.09, 5.20, &europeanGrid, 480.0);

    FusionReactorCore* fusionGrid[2] = { tokamakAlpha, tokamakBeta };

    for (int i = 0; i < 2; i++) {
        try {
            fusionGrid[i]->executePlasmaBurn();
        } catch (const PlasmaDisruptionException& e) {
            cout << "EXCEPTION CAUGHT -> " << e.what() << endl;
        }
    }

    double combinedBaselodMW = *tokamakAlpha + *tokamakBeta;
    cout << "\nCombined Dual-Reactor Baseload Output: " << fixed << setprecision(1) << combinedBaselodMW << " MW" << endl;

    ReactorSafetyCommissioner commissioner;
    commissioner.injectNeonKillerPellet(*tokamakAlpha);

    cout << "\nActive Fusion Reactors: " << FusionReactorCore::activeReactors << endl;

    for (int i = 0; i < 2; i++) {
        delete fusionGrid[i];
    }

    cout << "Active Reactors After Shutdown: " << FusionReactorCore::activeReactors << endl;

    return 0;
}
