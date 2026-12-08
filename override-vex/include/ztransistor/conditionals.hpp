#pragma once
#include "pros/misc.h"
#include "zamp/virtualController.hpp"
#include "ztransistor/consts.hpp"
#include "ztransistor/main.hpp"
namespace amp {
	namespace conditionals {
		class getNewPress : public command {
		public:
			explicit getNewPress(amp::virtualController& controller,
			                     pros::controller_digital_e_t button)
			    : controller(controller)
			    , button(button) {};
			bool run() override { return controller.getNewPress(button); }

		private:
			amp::virtualController& controller;
			pros::controller_digital_e_t button;
		};
	}

}