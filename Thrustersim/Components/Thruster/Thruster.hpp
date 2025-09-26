// ======================================================================
// \title  Thruster.hpp
// \author wesleymaa
// \brief  hpp file for Thruster component implementation class
// ======================================================================

#ifndef Components_Thruster_HPP
#define Components_Thruster_HPP

#include "Thrustersim/Components/Thruster/ThrusterComponentAc.hpp"

namespace Components {

class Thruster final : public ThrusterComponentBase {
  public:
    // ----------------------------------------------------------------------
    // Component construction and destruction
    // ----------------------------------------------------------------------

    enum ThrusterState {
      OFF,
      IDLE,
      BURNING
    };

    ThrusterState thruster_state = OFF;

    U32 burn_count = 0;
    U32 burn_time_remaining_s = 0;

    //! Construct Thruster object
    Thruster(const char* const compName  //!< The component name
    );

    //! Destroy Thruster object
    ~Thruster();

  private:
    // ----------------------------------------------------------------------
    // Handler implementations for typed input ports
    // ----------------------------------------------------------------------

    //! Handler implementation for run
    void run_handler(FwIndexType portNum,  //!< The port number
                     U32 context           //!< The call order
                     ) override;

  private:
    // ----------------------------------------------------------------------
    // Handler implementations for commands
    // ----------------------------------------------------------------------

    //! Handler implementation for command TURN_ON
    //!
    //! Command to go from state OFF -> IDLE
    void TURN_ON_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                            U32 cmdSeq            //!< The command sequence number
                            ) override;

    //! Handler implementation for command TURN_OFF
    //!
    //! Command to go from state IDLE -> OFF
    void TURN_OFF_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                             U32 cmdSeq            //!< The command sequence number
                             ) override;

    //! Handler implementation for command FIRE_THRUSTER
    //!
    //! Command to initialize a burn
    void FIRE_THRUSTER_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                                  U32 cmdSeq,           //!< The command sequence number
                                  U32 duration_s) override;

    //! Handler implementation for command ABORT_BURN
    //!
    //! Command to abort burn
    void ABORT_BURN_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                               U32 cmdSeq            //!< The command sequence number
                               ) override;
};

}  // namespace Components

#endif
