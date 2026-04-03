/*
 * This file is part of the ZombieVerter project.
 *
 * Copyright (C) 2023 Damien Maguire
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

#ifndef BrusaBDC668_DCDC_H
#define BrusaBDC668_DCDC_H
#include <stdint.h>
#include "canhardware.h"
//#include "dcdc.h"
#include "params.h"
#include "TDCDC.h"
#include "bdc668_vcan.h"

/* This is an interface for the Brusa BDC668 Traction DC-DC converter
 * https://www.brusahypower.com/portfolio/bdc668/
 */

class BDC668: public TDCDC
{
	public:
		void Init();
		void DeInit() override;
		void Task10Ms()override;
		void Task100Ms()override;
		void SetCanInterface(CanHardware* c) override;
		//void RegisterCanMessages(CanHardware* can);
		void DecodeCAN(int, uint8_t *) override;

		float Temperature = 0; // Coolant temperature

	protected:
		CanHardware* can;

	private:
		void HandleStateActual(uint8_t *data);
		void HandleErrorsWarnings(uint8_t *data);
		void HandleLSActual(uint8_t *data);
		void HandleHSActual(uint8_t *data);
		void HandleCrashEvent(uint8_t *data);

		//uint8_t timer500=0;
		
		// Actual values taken from the BDC668
		float ls_voltage = 0;
		float ls_current = 0;
		float hs_voltage = 0;
		float hs_current = 0;

		//Target limits for the BDC668, which we update based on the current operating mode and any active errors or warnings
		float hs_voltage_target_run = 0;
		float hs_voltage_target_charge = 0;

		// Control Limits
		float ls_voltage_min = 0;
		float ls_current_min = 0;
		float hs_voltage_min = 0;
		float hs_current_min = 0;
		float ls_voltage_max = 0;
		float ls_current_max = 0;
		float hs_voltage_max = 0;
		float hs_current_max = 0;

		bool crash_event = false;
		bool error_event = false;
		bool warning_event = false;
	};
#endif // BrusaBDC668_DCDC_H


