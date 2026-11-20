#include "zamp/airCylinder.hpp"
#include "zamp/state.hpp"
#include <string>
#include <unordered_map>
#include <vector>

namespace amp {
	class testState : public amp::state {
	public:
		testState(
		    std::unordered_map<std::string, std::vector<amp::motor>>& motors,
		    std::unordered_map<std::string, std::vector<amp::airCylinder>>&
		        airs,
		    int exampleMod)
		    : state("state", motors, airs)
		    , exampleMod(exampleMod) {}
		void activate() override { motor("4", 2).set(exampleMod); }

	private:
		int exampleMod;
	};
}