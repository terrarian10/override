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
		    : state("state", motors, airs)
		    , t_height(t_height) {
			for (auto& mot : motors["main_lift"]) {
				mot.set_rotation(0);
			}
		}
		void activate() override {
			if (height < t_height) {
				for (auto& v : getMotors()) {
					for (auto& mot : v.second) {
						mot.set(12000);
					}
				}
			}
			if (height > t_height) {
				for (auto& v : getMotors()) {
					for (auto& mot : v.second) {
						mot.set(-12000);
					}
				}
			}
		}
		void gatherData() override {
			height += motor("mainLift", 0).get(motorStats::ROTATION) + oldR;
			oldR = motor("mainLift", 0).get(motorStats::ROTATION);
		}

	private:
		float oldR = 0;
		float& t_height;
		float height = 0;
	};
}