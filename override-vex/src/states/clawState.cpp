#include "pros/distance.hpp"
#include "zamp/airCylinder.hpp"
#include "zamp/motor.hpp"
#include "zamp/state.hpp"
#include <string>
#include <unordered_map>
#include <vector>

namespace amp {
    class clawState : public amp::state {
    public:
        clawState(
            std::unordered_map<std::string, std::vector<amp::motor>>& motors,
            std::unordered_map<std::string, std::vector<amp::airCylinder>>&
                airs,
            bool& isOpen,
            pros::Distance& distanceSensor)
            : state(motors, airs)
            , isOpen(isOpen)
            , isRestricted(false) {
            for (auto& mot : motors["claw"]) {
                mot.set_rotation(0);
            }
        }
        void activate() override {
            if (isOpen) {
                for (auto& v : getMotors()) {
                    for (auto& mot : v.second) {
                        mot.set(12000);
                    }
                }

            } else {
                for (auto& v : getMotors()) {
                    for (auto& mot : v.second) {
                        mot.set(-12000 + (isRestricted * 6000));
                    }
                }
            }
        }
        void gatherData() override {
            if (getMotors().at("claw").at(0).get(motorStats::EFFICIENCY) < 33) {
                isRestricted = true;
            } else {
                isRestricted = false;
            }
        }

    private:
        bool& isOpen;
        bool isRestricted;
    };
}