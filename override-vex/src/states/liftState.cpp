#include "pros/distance.hpp"
#include "zamp/airCylinder.hpp"
#include "zamp/motor.hpp"
#include "zamp/state.hpp"
#include <string>
#include <unordered_map>
#include <vector>

namespace amp {
	class liftState : public amp::state {
	public:
		liftState(
		    std::unordered_map<std::string, std::vector<amp::motor>>& motors,
		    std::unordered_map<std::string, std::vector<amp::airCylinder>>&
		        airs,
		    float& t_height,
		    pros::Distance& distanceSensor)
		    : state(motors, airs)
		    , t_height(t_height)
		    , distanceSensor(distanceSensor) {
			for (auto& mot : motors["lift"]) {
				mot.set_rotation(0);
			}
			error = distanceSensor.get_distance() / 10.0f;
		}
		void activate() override {
			if (height < t_height - 3) {
				for (auto& v : getMotors()) {
					for (auto& mot : v.second) {
						mot.set(12000);
					}
				}
			} else if (height > t_height + 3 && height > 2) {
				for (auto& v : getMotors()) {
					for (auto& mot : v.second) {
						if (height > 15) {
							mot.set(-12000);
						} else {
							mot.set(-6000);
						}
					}
				}
			} else {
				for (auto& v : getMotors()) {
					for (auto& mot : v.second) {
						mot.set(0);
					}
				}
			}
			std::cout << "Current height: " << height
			          << "Target Height: " << t_height << std::endl;
		}
		void gatherData() override {
			if (distanceSensor.get_distance() < 200) {
				height = distanceSensor.get_distance() / 10.0f - error;
			} else {
				height +=
				    getMotors().at("lift").at(0).get(motorStats::ROTATION) /
				    (93.8 / 1700); // 1700 to top
			}
			getMotors().at("lift").at(0).set_rotation(0);
		}

	private:
		float oldR = 0;
		float& t_height;
		float height = 0;
		float error;
		pros::Distance& distanceSensor;
	};
}