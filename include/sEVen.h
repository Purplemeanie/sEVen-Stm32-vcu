/*
 * This file is part of the stm32-vcu project.
 *
 * Copyright (C) 2021 Damien Maguire
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef sEVen_h
#define sEVen_h

/*  This library supports the Powertrain CAN messages for the BMW E39 for driving dash gauges, putting out malf lights etc

*/

#include <stdint.h>
#include "vehicle.h"

class sEVen: public Vehicle
{

	public:
		void SetCanInterface(CanHardware* c);
		void Task10Ms();
		void Task100Ms();
		void SetRevCounter(int s) { speed = s; }
		void SetTemperatureGauge(float temp);
		void DecodeCAN(int id, uint32_t* data);
		bool Ready();
		bool Start();

	private:

		uint16_t speed;
		void HandleMsgXXX();
		bool found_start_rising = false;
};

#endif /* sEVen_h */

