/*
 * This file is part of the ZombieVerter project.
 *
 * Copyright (C) 2026 Damien Maguire, John Martin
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

#include <BrusaBDC668_DCDC.h>

#include "errormessage.h"

extern bool chargeMode;

/* This is an interface for the Brusa BDC668 Traction DC-DC converter
 * https://www.brusahypower.com/portfolio/bdc668/
 */

void BDC668::Init(){}
void BDC668::DeInit() {}
void BDC668::Task10Ms() {}
// void BDC668::RegisterCanMessages(CanHardware* c)

void BDC668::SetCanInterface(CanHardware* c)
{
	/*
	BDC668_LS_VALUE_LIMITS_FRAME_ID (0x348u)
	BDC668_ERRORS_WARNINGS_FRAME_ID (0x320u)
	BDC668_LS_ACTUAL_FRAME_ID (0x361u)
	BDC668_ZMEAS_FRAME_ID (0x380u)
	BDC668_CRASH_EVENT_FRAME_ID (0x379u)
	BDC668_IMD_ACTUAL_FRAME_ID (0x390u)
	BDC668_STATE_ACTUAL_FRAME_ID (0x310u)
	BDC668_STATE_REQUEST_FRAME_ID (0x308u)
	BDC668_HS_ACTUAL_FRAME_ID (0x351u)
	BDC668_HS_VALUE_LIMITS_FRAME_ID (0x338u)
	*/

	can = c;
	can->RegisterUserMessage(BDC668_STATE_ACTUAL_FRAME_ID);
	can->RegisterUserMessage(BDC668_ERRORS_WARNINGS_FRAME_ID);
	can->RegisterUserMessage(BDC668_LS_ACTUAL_FRAME_ID);
	can->RegisterUserMessage(BDC668_HS_ACTUAL_FRAME_ID);
	can->RegisterUserMessage(BDC668_CRASH_EVENT_FRAME_ID);
}

// Process voltage , current and temperature message from the Model s/x DCDC converter.

// NOTE 
// We process the currents and voltages directly into the parameter database here rather than
// passing them back to the main application, in utils.cpp (ProcessUDC) as this makes it easier to integrate with
// existing code that expects to read these values from the parameter database.
// It also means we can avoid making changes to the main application code to support this new hardware.
void BDC668::DecodeCAN(int id, uint8_t *data)
{
	switch (id)
	{
		case BDC668_STATE_ACTUAL_FRAME_ID:
			HandleStateActual(data);
			break;
		case BDC668_ERRORS_WARNINGS_FRAME_ID:
			HandleErrorsWarnings(data);
			break;
		case BDC668_LS_ACTUAL_FRAME_ID:
			HandleLSActual(data);
			break;
		case BDC668_HS_ACTUAL_FRAME_ID:
			HandleHSActual(data);
			break;
		case BDC668_CRASH_EVENT_FRAME_ID:
			HandleCrashEvent(data);
			break;
		default:
			break;
	}
}

// Handle incoming CAN messages
void BDC668::HandleStateActual(uint8_t *data)
{
	bdc668_state_actual_t state_actual_msg;
	bdc668_state_actual_unpack(&state_actual_msg, (uint8_t*)data, 8);
}

void BDC668::HandleErrorsWarnings(uint8_t *data)
{
	bdc668_errors_warnings_t errors_warnings_msg;
	bdc668_errors_warnings_unpack(&errors_warnings_msg, (uint8_t*)data, 8);

	if (errors_warnings_msg.error_01_request)    { ErrorMessage::Post(ERR_BDC_01_REQUEST);    error_event   = true; }
	if (errors_warnings_msg.error_02_uls)        { ErrorMessage::Post(ERR_BDC_02_ULS);        error_event   = true; }
	if (errors_warnings_msg.error_03_uhs)        { ErrorMessage::Post(ERR_BDC_03_UHS);        error_event   = true; }
	if (errors_warnings_msg.error_04_uhs_uls)    { ErrorMessage::Post(ERR_BDC_04_UHS_ULS);    error_event   = true; }
	if (errors_warnings_msg.error_05_t30_oo_r)   { ErrorMessage::Post(ERR_BDC_05_T30_OO_R);   error_event   = true; }
	if (errors_warnings_msg.error_06_emergency)  { ErrorMessage::Post(ERR_BDC_06_EMERGENCY);  error_event   = true; }
	if (errors_warnings_msg.error_07_can)        { ErrorMessage::Post(ERR_BDC_07_CAN_E);      error_event   = true; }
	if (errors_warnings_msg.error_08_otp)        { ErrorMessage::Post(ERR_BDC_08_OTP);        error_event   = true; }
	if (errors_warnings_msg.error_09_act_disch)  { ErrorMessage::Post(ERR_BDC_09_ACT_DISCH);  error_event   = true; }
	if (errors_warnings_msg.error_10_lvps)       { ErrorMessage::Post(ERR_BDC_10_LVPS);       error_event   = true; }
	if (errors_warnings_msg.error_11_control_u)  { ErrorMessage::Post(ERR_BDC_11_CONTROL_U);  error_event   = true; }
	if (errors_warnings_msg.error_12_sensors)    { ErrorMessage::Post(ERR_BDC_12_SENSORS);    error_event   = true; }
	if (errors_warnings_msg.error_13_i_loop)     { ErrorMessage::Post(ERR_BDC_13_I_LOOP);     error_event   = true; }
	if (errors_warnings_msg.error_14_t15)        { ErrorMessage::Post(ERR_BDC_14_T15);        error_event   = true; }
	if (errors_warnings_msg.error_xx_ils)        { ErrorMessage::Post(ERR_BDC_XX_ILS);        error_event   = true; }
	if (errors_warnings_msg.error_xx_ihs)        { ErrorMessage::Post(ERR_BDC_XX_IHS);        error_event   = true; }
	if (errors_warnings_msg.error_15_init)       { ErrorMessage::Post(ERR_BDC_15_INIT);       error_event   = true; }
	if (errors_warnings_msg.error_xx_generic)    { ErrorMessage::Post(ERR_BDC_XX_GENERIC_E);  error_event   = true; }
	if (errors_warnings_msg.warning_02_otp_ext)  { ErrorMessage::Post(ERR_BDC_02_OTP_EXT);    warning_event = true; }
	if (errors_warnings_msg.warning_03_otp_int)  { ErrorMessage::Post(ERR_BDC_03_OTP_INT);    warning_event = true; }
	if (errors_warnings_msg.warning_04_uhs)      { ErrorMessage::Post(ERR_BDC_04_UHS);        warning_event = true; }
	if (errors_warnings_msg.warning_05_uls)      { ErrorMessage::Post(ERR_BDC_05_ULS);        warning_event = true; }
	if (errors_warnings_msg.warning_06_t30_oo_r) { ErrorMessage::Post(ERR_BDC_06_T30_OO_R);   warning_event = true; }
	if (errors_warnings_msg.warning_07_can)      { ErrorMessage::Post(ERR_BDC_07_CAN_W);      warning_event = true; }
	if (errors_warnings_msg.warning_xx_generic)  { ErrorMessage::Post(ERR_BDC_XX_GENERIC_W);  warning_event = true; }
}



void BDC668::HandleLSActual(uint8_t *data)
{
	bdc668_ls_actual_t ls_actual_msg;
	bdc668_ls_actual_unpack(&ls_actual_msg, (uint8_t*)data, 8);
	ls_current = bdc668_ls_actual_ils_actual_decode(ls_actual_msg.ils_actual);
	ls_voltage = bdc668_ls_actual_uls_actual_decode(ls_actual_msg.uls_actual);
	float kw = (ls_voltage * ls_current) / 1000;

	// For the moment lets also set the regular udc and idc values here. We'll replave with IVT-S values evenutually.
	// Note that this udc works with processSpeed in utils.ccp at the moment because we rely on a default case rather than any shunt values.
	Param::SetFloat(Param::udc, float(ls_voltage));
	Param::SetFloat(Param::idc, float(ls_current));
	Param::SetFloat(Param::udc_LS, float(ls_voltage));
	Param::SetFloat(Param::idc_LS, float(ls_current));
	Param::SetFloat(Param::power, kw);
}

void BDC668::HandleHSActual(uint8_t *data)
{
	bdc668_hs_actual_t hs_actual_msg;
	bdc668_hs_actual_unpack(&hs_actual_msg, (uint8_t*)data, 8);
	hs_current = bdc668_hs_actual_ihs_actual_decode(hs_actual_msg.ihs_actual);
	hs_voltage = bdc668_hs_actual_uhs_actual_decode(hs_actual_msg.uhs_actual);

	Param::SetFloat(Param::udc_HS, float(hs_voltage));
	Param::SetFloat(Param::idc_HS, float(hs_current));
}

void BDC668::HandleCrashEvent(uint8_t *data)
{
}

// Send control messages to the BDC668 every 10ms, 
//based on the current operating mode and any active errors or warnings.
void BDC668::Task100Ms() {

	//int ret = 0;
	int opmode = Param::GetInt(Param::opmode);
	hs_voltage_target_run = Param::GetFloat(Param::TDCRSetPnt);
	hs_voltage_target_charge = Param::GetFloat(Param::TDCCSetPnt);

	float hs_voltage_target = 0;
	if(chargeMode) {
		hs_voltage_target = hs_voltage_target_charge;
	} else {
		hs_voltage_target = hs_voltage_target_run;
	}

	// Set up State Request message
	uint8_t state_bytes[8];
	bdc668_state_request_t state_request_msg;

	bdc668_state_request_init(&state_request_msg);
	// Common fields
	state_request_msg.imd_request = 0; // No insulation monitoring device request
	state_request_msg.zmeas_request = 0; // No impedance measurement request
	state_request_msg.zmeas_f_request = 0; // No impedance measurement injected current frequency request
	state_request_msg.zmeas_a_request = 0; // No impedance measurement injected current amplitude request


	if(error_event || warning_event) {
		// If we have an active error, warning or crash event, let's clear it and see what happens
		state_request_msg.clr_error_request = BDC668_STATE_ACTUAL_ERROR_ACTUAL_ACTIVE__FLAG_CHOICE;
	} else {
		state_request_msg.clr_error_request = BDC668_STATE_ACTUAL_ERROR_ACTUAL_NO__FLAG_CHOICE;
	}

	if(opmode == MOD_OFF) {

		// Work out new Control Limits
		ls_voltage_min = 0;
		ls_voltage_max = 100.0;
		ls_current_min = 0;
		ls_current_max = 5.0;

		hs_voltage_min = 0;
		hs_voltage_max = 300.0;
		hs_current_min = 0;
		hs_current_max = 5.0;
		
		// Prepare state request message
		state_request_msg.state_request = BDC668_STATE_REQUEST_STATE_REQUEST_STANDBY__REQU_CHOICE;
		state_request_msg.control_mode_request = BDC668_STATE_REQUEST_CONTROL_MODE_REQUEST_UHS_CHOICE;
		uint16_t value_request = bdc668_state_request_value_request_encode(0); // 400 // Setpoint value request
		state_request_msg.value_request = value_request; // This is the setpoint value request. Depending on control mode, it can be either a voltage or current value.

	} else if(opmode == MOD_PRECHARGE) {

		// Work out new Control Limits
		ls_voltage_min = 0;
		ls_voltage_max = 100.0;
		ls_current_min = -1.0;
		ls_current_max = 10.0;

		hs_voltage_min = 0;
		hs_voltage_max = 300.0;
		hs_current_min = -1.0;
		hs_current_max = 5.0;
		
		// Prepare state request message
		state_request_msg.state_request = BDC668_STATE_REQUEST_STATE_REQUEST_RUN__REQU_CHOICE;
		state_request_msg.control_mode_request = BDC668_STATE_REQUEST_CONTROL_MODE_REQUEST_UHS_CHOICE;
		uint16_t value_request = bdc668_state_request_value_request_encode(hs_voltage_target); 
		state_request_msg.value_request = value_request; // This is the setpoint value request. Depending on control mode, 
														 // it can be either a voltage or current value.

	} else if(opmode == MOD_RUN || opmode == MOD_CHARGE) {

		// Work out new Control Limits
		ls_voltage_min = 0;
		ls_voltage_max = 100.0;
		ls_current_min = -1.0;
		ls_current_max = 10.0;

		hs_voltage_min = 0;
		hs_voltage_max = 300.0;
		hs_current_min = -1.0;
		hs_current_max = 5.0;
		
		// Prepare state request message
		state_request_msg.state_request = BDC668_STATE_REQUEST_STATE_REQUEST_RUN__REQU_CHOICE;
		state_request_msg.control_mode_request = BDC668_STATE_REQUEST_CONTROL_MODE_REQUEST_UHS_CHOICE;
		uint16_t value_request = bdc668_state_request_value_request_encode(hs_voltage_target); // Minimum UHS is 250V by the looks of it
		state_request_msg.value_request = value_request; // This is the setpoint value request. Depending on control mode, it can be either a voltage or current value.

	} else {

		// Work out new Control Limits
		ls_voltage_min = 0;
		ls_voltage_max = 100.0;
		ls_current_min = 0;
		ls_current_max = 5.0;

		hs_voltage_min = 0;
		hs_voltage_max = 200.0;
		hs_current_min = 0;
		hs_current_max = 5.0;

		// Prepare state request message
		state_request_msg.state_request = BDC668_STATE_REQUEST_STATE_REQUEST_SHUTDOWN__REQU_CHOICE;
		state_request_msg.control_mode_request = 0;
		uint16_t value_request = bdc668_state_request_value_request_encode(0); // Setpoint value request
		state_request_msg.value_request = value_request; // This is the setpoint value request. Depending on control mode, it can be either a voltage or current value.
	}

	// Set up High Side Voltage and current limits
	uint8_t hs_limits_bytes[8];
	bdc668_hs_value_limits_t hs_limits_msg;
	hs_limits_msg.ihs_maximum = bdc668_hs_value_limits_ihs_maximum_encode(hs_current_max);
	hs_limits_msg.ihs_minimum = bdc668_hs_value_limits_ihs_minimum_encode(hs_current_min);
	hs_limits_msg.uhs_maximum = bdc668_hs_value_limits_uhs_maximum_encode(hs_voltage_max);
	hs_limits_msg.uhs_minimum = bdc668_hs_value_limits_uhs_minimum_encode(hs_voltage_min);
	bdc668_hs_value_limits_pack(hs_limits_bytes, &hs_limits_msg, 8);
	can->Send(BDC668_HS_VALUE_LIMITS_FRAME_ID, hs_limits_bytes, 8);

	// Set up Low Side Voltage and current limits
	uint8_t ls_limits_bytes[8];
	bdc668_ls_value_limits_t ls_limits_msg;
	ls_limits_msg.ils_maximum = bdc668_ls_value_limits_ils_maximum_encode(ls_current_max);
	ls_limits_msg.ils_minimum = bdc668_ls_value_limits_ils_minimum_encode(ls_current_min);
	ls_limits_msg.uls_maximum = bdc668_ls_value_limits_uls_maximum_encode(ls_voltage_max);
	ls_limits_msg.uls_minimum = bdc668_ls_value_limits_uls_minimum_encode(ls_voltage_min);
	bdc668_ls_value_limits_pack(ls_limits_bytes, &ls_limits_msg, 8);
	can->Send(BDC668_LS_VALUE_LIMITS_FRAME_ID, ls_limits_bytes, 8);

	bdc668_state_request_pack(state_bytes, &state_request_msg, 8);
	can->Send(BDC668_STATE_REQUEST_FRAME_ID, state_bytes, 8);

}

