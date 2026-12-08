
#pragma once

#include "pros/distance.hpp"
#include "pros/rotation.hpp"
#include "zamp/state.hpp"
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
// Mechanisms

namespace amp {
	// Sensors
	struct objectSensors {
		std::optional<pros::Distance> distanceSensor;
		std::optional<pros::Distance> distanceSensor2;

		std::optional<pros::Rotation> rotationSensor;
		std::optional<pros::Rotation> rotationSensor2;
	};

	// WHy is this called object and not mechanism or subsystem oR SOMETHING. I
	// named it tf am i doin
	class object {
	public:
		explicit object( // Initialize it
		    std::unordered_map<std::string, std::vector<amp::motor>>& motors,
		    std::unordered_map<std::string, std::vector<amp::airCylinder>>&
		        airs)
		    : motors(motors)
		    , airs(airs) {}

		// How to properly kill
		virtual ~object() = default;

		// Disable copying
		object(const object&) = delete;
		object& operator=(const object&) = delete;

		// Enable moving
		object(object&&) = default;
		object& operator=(object&&) = delete;

		// Add a state to the list of possible states. You gotta to this schitzo
		// stuff because of funny inheritance messer-upery
		template<typename T, typename... Args>
		void addState(const std::string& id, Args&&... args) {
			auto newState =
			    std::make_unique<T>(motors, airs, std::forward<Args>(args)...);

			states.insert_or_assign(id, std::move(newState));
		}

		// Sets active state, also pretty self explanitory
		void setState(const std::string id) {
			auto it = states.find(id);

			if (it == states.end()) {
				throw std::out_of_range("State not found: " + id);
			}

			it->second->activate();
			activeState = id;
		}

		void update() {
			getActiveState().gatherData();
			getActiveState().activate();
		}

		amp::state& getActiveState() { return *states.at(activeState); }

		const std::string& getActiveStateId() const { return activeState; }
		std::unordered_map<std::string, std::vector<amp::motor>>& motors;
		std::unordered_map<std::string, std::vector<amp::airCylinder>>& airs;

	private:
		std::string activeState;

		std::unordered_map<std::string, std::unique_ptr<amp::state>> states;
	};

}
