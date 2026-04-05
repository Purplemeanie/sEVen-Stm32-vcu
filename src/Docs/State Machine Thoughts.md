## MAIN ➜ Task10Ms

```c

    MOD_OFF :
        if T15 --> MOD_IGNITION

    MOD_IGNITION :
        if any_errors --> MOD_ERROR

    MOD_LS_PRECHARGE :
        if any_errors 
          ls_precharge_timeout ||
          vehicle !ready ||
          start_stop 
            --> MOD_SHUTDOWN

    MOD_HS_PRECHARGE :
        if any_errors ||
          hs_precharge_timeout ||
          vehicle !ready ||
          start_stop 
          --> MOD_SHUTDOWN 

    MOD_RUN : 
        if any_errors ||
          inverter_status() != RUNNING ||
          tdcdc_status() != RUNNING ||
          vehicle !ready ||
          start_stop 
            --> MOD_SHUTDOWN

    MOD_SHUTDOWN :
        if any_errors --> MOD_ERROR

    MOD_ERROR :
        if !any_errors 
            if T15 --> MOD_OFF
            else --> MOD_IGNITION
        
```

## Vehicle ➜ Task10Ms

```c
        case MOD_OFF :
        case MOD_IGNITION :
        case MOD_PRECHARGE :
        case MOD_RUN :
        case MOD_SHUTDOWN :
        case MOD_ERROR :
```

## Contactor_Control ➜ Task10Ms

### Precharge Timing Sequence

| OPMode    | Precharge State    | Duration                   | Next State         |
|-----------|--------------------|----------------------------|--------------------|
| OFF       | ALL_OPEN           |                            | NEG_CLOSED         |
| IGNITION  | ALL_OPEN           |                            | NEG_CLOSED         |
| PRECHARGE | ALL_OPEN           |                            | NEG_CLOSED         |
| PRECHARGE | NEG_CLOSED         | 250ms                      | NEG_AND_PRE_CLOSED |
| PRECHARGE | NEG_AND_PRE_CLOSED | WAIT FOR SET POINT + 250ms | ALL_CLOSED         |
| PRECHARGE | ALL_CLOSED         | 250ms                      | NEG_AND_POS_CLOSED |
| PRECHARGE | NEG_AND_POS_CLOSED |                            | RUN                |
| RUN       | NEG_AND_POS_CLOSED | XXX                        | SHUTDOWN           |
| SHUTDOWN  | NEG_AND_POS_CLOSED | TDCDC+INV Standby          | ALL_OPEN           |

```c    
#define NEG_CLOSED_WAIT_MS         250
#define ALL_CLOSED_WAIT_MS         250
#define NEG_AND_PRE_CLOSED_WAIT_MS 250
#define NEG_CONTACTOR 0
#define PRE_CONTACTOR 1
#define POS_CONTACTOR 2
#define CLOSED true
#define OPEN  false

    public:
        // This is the overall state of the contactors and precharge state
        enum contactors_state
        {
            ALL_OPEN = 0,
            PRECHARGING,
            PRECHARGED,
            PRECHARGE_TIMEOUT,
            WELDED
        }

        bool go();
        bool stop();
        contactors_state status();
        bool set_precharge_timeout(int timeout_ms);
        bool set_precharge_target_volts(float);
        bool set_precharge_target_percent(float);
        int  get_welded_contactors();

    private:
        // As we sequence through the precharge process, keep track of what contactors are closed
        enum sequence_state
        {
            ALL_OPEN,
            NEG_CLOSED,
            NEG_AND_PRE_CLOSED,
            ALL_CLOSED,
            NEG_AND_POS_CLOSED,
        }
        bool go = false; // By implication !Go is Stop
        contactors_state state = ALL_OPEN;
        sequence_state sequence = ALL_OPEN;
        int precharge_timeout_ms = 2500;
        float precharge_target_volts = 1000.0;
        bool welded[3] = {false, false, false};
        bool contactors[3] = {OPEN, OPEN, OPEN};
        bool error = false;

void set_contactors(bool contactors[3])
{
    contactors[PRE_CONTACTOR] ? IOMatrix::GetPin(IOMatrix::NEGCONTACTOR)->Set() : 
        IOMatrix::GetPin(IOMatrix::NEGCONTACTOR)->Clear();
    contactors[NEG_CONTACTOR] ? DigIo::prec_out.Set() : DigIo::prec_out.Clear()
    contactors[NEG_CONTACTOR] ? DigIo::dcsw_out.Set() : DigIo::dcsw_out.Clear()
}

    switch(state)
        case OFF:
            all_contactors_off()


```

## TractionDCDC ➜ Task10Ms

Thinking that BDC668 driver has it's own state machine.

Also probably worth having a pattern where we keep state and last_state. So when we enter a new state we set whatever timers we want at entry. The other option is to set timers at the point we determine we need to transition to a new state... _BUT_ make sure all timers are set with #defines. That means we can't set the timer to a different value depending on how we enter a state.

| State     | Precharge State    | Duration                   | Next State         |
|-----------|--------------------|----------------------------|--------------------|
| OFF       | ALL_OPEN           |                            | NEG_CLOSED         |


```c
enum Commands
{
    Enable
    Run
    Shutdown
    EmergencyShutdown
    Disable
}
enum Status
{
    case MOD_OFF :
    case MOD_IGNITION :
    case MOD_PRECHARGE :
    case MOD_RUN :
    case MOD_SHUTDOWN :
    case MOD_ERROR :
}

switch(mode)
    case OFF:
    case INIT:
    case READY:
    // case LS_PRECHARGING: // Not used
    case HS_PRECHARGING:
    case PRECHARGED:
    case RUNNING:
    case SHUTDOWN:
    case EMERGENCY_SHUTDOWN:
    case ERROR:
```

