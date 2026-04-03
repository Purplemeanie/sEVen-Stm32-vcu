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

#include "sEVen.h"
#include "stm32_can.h"
#include "utils.h"
#include "digio.h"
#include "my_math.h"

static uint8_t counter_329 = 0;
static uint8_t ABSMsg = 0;
static uint16_t Consumption = 0;
static uint16_t tempValue = 0;

/////////////////////////////////////////////////////////////////////////////////////////////////////

void sEVen::Task10Ms()
{

}

void sEVen::Task100Ms()
{

}

void sEVen::SetCanInterface(CanHardware* c)
{
    can = c;

    //can->RegisterUserMessage(0x153);//E39/E46 ASC1 message
    //can->RegisterUserMessage(0x1F3);//E39/E46 ASC3 message
}

void sEVen::SetTemperatureGauge(float temp)
{
    //tempValue = utils::change(temp,15,80,88,254); //Map to e39 temp gauge
}

bool sEVen::Ready()
{
    return DigIo::t15_digi.Get();
}

// I'm using this as a Start/Stop signal.
// Needs to only return true if the start signal has just gone high, to avoid running through the RUN mode if precharge phase is shorter than START pressed duration.
bool sEVen::Start()
{
    // Only detect rising edges of start signal
    if(Param::GetBool(Param::din_start) && !found_start_rising)
    {
        found_start_rising = true;
        return true;
    }
    else if(!Param::GetBool(Param::din_start))
    {
        found_start_rising = false;
    }
    return false;
}
//these messages go out on vehicle can and are specific to driving the E39 instrument cluster etc.
//Based on an MS43 DME

////////////////////// CAN Message Handling //////////////////////////////////////////////////////////
void sEVen::HandleMsgXXX()
{

}


void sEVen::DecodeCAN(int id, uint32_t* data)
{

}

