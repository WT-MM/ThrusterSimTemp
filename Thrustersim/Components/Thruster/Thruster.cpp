// ======================================================================
// \title  Thruster.cpp
// \author wesleymaa
// \brief  cpp file for Thruster component implementation class
// ======================================================================

#include "Thrustersim/Components/Thruster/Thruster.hpp"

namespace Components {

// ----------------------------------------------------------------------
// Component construction and destruction
// ----------------------------------------------------------------------

Thruster ::Thruster(const char* const compName) : ThrusterComponentBase(compName) {}

Thruster ::~Thruster() {}

// ----------------------------------------------------------------------
// Handler implementations for typed input ports
// ----------------------------------------------------------------------

void Thruster ::run_handler(FwIndexType portNum, U32 context) {
    if (this->thruster_state == BURNING){
        this->burn_time_remaining_s--;
        if (this->burn_time_remaining_s == 0){
            this->thruster_state = IDLE;
            this->log_ACTIVITY_LO_ThrusterTurnedOff();
        }
        this->tlmWrite_BurnTimeRemaining_S(this->burn_time_remaining_s);
    }
}

// ----------------------------------------------------------------------
// Handler implementations for commands
// ----------------------------------------------------------------------

void Thruster ::TURN_ON_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    if (this->thruster_state == OFF){
        this->thruster_state = IDLE;
        this->log_ACTIVITY_LO_ThrusterTurnedOn();
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
    } else {
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::EXECUTION_ERROR);
    }

}

void Thruster ::TURN_OFF_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    if(this->thruster_state == IDLE){
        this->thruster_state = OFF;
        this->log_ACTIVITY_LO_ThrusterTurnedOff();
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
    } else {
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::EXECUTION_ERROR);
    }
}

void Thruster ::FIRE_THRUSTER_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, U32 duration_s) {
    if(this->thruster_state == IDLE){
        this->thruster_state = BURNING;
        this->burn_time_remaining_s = duration_s;
        this->tlmWrite_BurnCounter(++this->burn_count);
        this->log_ACTIVITY_LO_ThrusterFired(duration_s);
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
    } else {
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::EXECUTION_ERROR);
    }
}

void Thruster ::ABORT_BURN_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    if(this->thruster_state == BURNING){
        this->thruster_state = IDLE;
        this->burn_time_remaining_s = 0;
        this->log_ACTIVITY_HI_BurnAborted();
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
    } else {
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::EXECUTION_ERROR);
    }
}

}  // namespace Components
