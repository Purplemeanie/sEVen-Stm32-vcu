# All you need to know about the sEVen Zombie
2026-01-03

## New Classes

| Derived From | New Class      | C File      | H File     |
| ------------ | -------------- | ----------- | ---------- |
| Vehicle      | sEVen          | sEven.cpp   | sEVen.h    |
| Inverter     | CTi4           | CTi4.cpp    | CTi4.h     |
| -            | BDC668         | BDC668.cpp  | BDC668.h   |
| BMS          | EMUS           | EMUS_G1.cpp | EMUS_G1.h. |

## 2026-03-30 Proposed Changes

- Allow START to be START/STOP: START -> as now, but While in RUN, START initiates transition to SHUTDOWN and then OFF (could just implement this inside sEVen.ccp??)
    - May need to debounce START.
- Change PCHFAIL state to be a SHUTDOWN state
- Change State Machine routing so all routes go through SHUTDOWN before OFF
- Ready() -> Status()? Do I need some sort of selectedVehicle.Status() -> Off, gettingReady, Ready, notReady, Running, Shutdown etc
- Better isolation of the various states - for instance SHUTDOWN will do all the shutdown before entering off - i.e. contactors all opened _before_ OFF
- Rethink how PRECHARGE is done so contactor welding algorith and 3 x voltages of ISA shunt are used as they're intended to be used
- Move device drivers into folders reflecting their classes [src and include] (Johanes seems to be doing this)
- Should there be a transition from Charging to OFF (SHUTDOWN) when !selectedVehicle.Ready()
