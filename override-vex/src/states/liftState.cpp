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
		    float& t_height)
		    : state(motors, airs)
		    , t_height(t_height) {
			for (auto& mot : motors["lift"]) {
				mot.set_rotation(0);
			}
		}
		void activate() override {
			if (height < t_height - 160) {
				for (auto& v : getMotors()) {
					for (auto& mot : v.second) {
						mot.set(6000);
					}
				}
			} else if (height > t_height + 160) {
				for (auto& v : getMotors()) {
					for (auto& mot : v.second) {
						mot.set(-6000);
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
			height +=
			    motor("lift", 0).get(motorStats::ROTATION) / 1000.0f + oldR;
		}

	private:
		float oldR = 0;
		float& t_height;
		float height = 0;
	};
}