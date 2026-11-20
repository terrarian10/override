#pragma once
#include "zamp/airCylinder.hpp"
#include "zamp/motor.hpp"
#include <string>
#include <unordered_map>
namespace amp {
	// A mech state
	class state {
	public:
		explicit state(
		    std::string id,
		    std::unordered_map<std::string, std::vector<amp::motor>>& motors,
		    std::unordered_map<std::string, std::vector<amp::airCylinder>>&
		        airs)
		    : airs(airs)
		    , motors(motors)
		    , id(std::move(id)) {};

		// How to properly die
		virtual ~state() = default;

		// Do nothing most of the time
		virtual void activate() = 0;

		// Gather le data or smth
		virtual void gatherData() = 0;

		// Whats my nameee whats my nameee
		const std::string& getId() const { return id; }

	protected:
		// HE PROTECC from others. not the children. Its open to children.
		amp::airCylinder& air(const std::string& group, int number) {
			return airs.at(group).at(number);
		}
		amp::motor& motor(const std::string& group, int number) {
			return motors.at(group).at(number);
		}
		std::unordered_map<std::string, std::vector<amp::motor>>& getMotors() {
			return motors;
		};
		std::unordered_map<std::string, std::vector<amp::airCylinder>>&
		getAirs() {
			return airs;
		};

	private:
		// Still in the  closet
		std::unordered_map<std::string, std::vector<amp::airCylinder>>& airs;
		std::unordered_map<std::string, std::vector<amp::motor>>& motors;
		std::string id;
	};
}