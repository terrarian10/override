#pragma once
#include "pros/misc.h"
#include "zamp/virtualController.hpp"
#include "ztransistor/consts.hpp"
#include "ztransistor/main.hpp"
#include <functional>
namespace amp {
	namespace standard {
		template<typename T, typename V = T>
		class setV : public command {
		private:
			T& variable;
			std::function<V()> value;

		public:
			// Ordinary value
			setV(T& variable, V value)
			    : variable(variable)
			    , value([value]() { return value; }) {}

			// Callable object
			setV(T& variable, std::function<V()> value)
			    : variable(variable)
			    , value(std::move(value)) {}

			bool run() override {
				variable = value();
				return true;
			}
		};
	}

}