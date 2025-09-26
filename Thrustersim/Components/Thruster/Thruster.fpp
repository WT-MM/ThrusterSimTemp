module Components {
    @ simulated thruster component
    active component Thruster {

        # One async command/port is required for active components
        # This should be overridden by the developers with a useful command/port

        @ Command to go from state OFF -> IDLE
        async command TURN_ON()

        @ Event emitted on transition from OFF -> IDLE
        event ThrusterTurnedOn severity activity low format "Thruster set to IDLE"

        @ Command to go from state IDLE -> OFF
        async command TURN_OFF()
        event ThrusterTurnedOff severity activity low format "Thruster set to OFF"

        @ Command to initialize a burn
        async command FIRE_THRUSTER(duration_s: U32)
        event ThrusterFired(duration_s: U32) severity activity low format "Thruster fired for {} seconds"

        @ Command to abort burn
        async command ABORT_BURN()
        event BurnAborted severity activity high format "Burn aborted"

        telemetry BurnCounter: U32
        telemetry BurnTimeRemaining_S: U32

        sync input port run: Svc.Sched

        ##############################################################################
        #### Uncomment the following examples to start customizing your component ####
        ##############################################################################

        # @ Example async command
        # async command COMMAND_NAME(param_name: U32)

        # @ Example telemetry counter
        # telemetry ExampleCounter: U64

        # @ Example event
        # event ExampleStateEvent(example_state: Fw.On) severity activity high id 0 format "State set to {}"

        # @ Example port: receiving calls from the rate group
        # sync input port run: Svc.Sched

        # @ Example parameter
        # param PARAMETER_NAME: U32

        ###############################################################################
        # Standard AC Ports: Required for Channels, Events, Commands, and Parameters  #
        ###############################################################################
        @ Port for requesting the current time
        time get port timeCaller

        @ Port for sending command registrations
        command reg port cmdRegOut

        @ Port for receiving commands
        command recv port cmdIn

        @ Port for sending command responses
        command resp port cmdResponseOut

        @ Port for sending textual representation of events
        text event port logTextOut

        @ Port for sending events to downlink
        event port logOut

        @ Port for sending telemetry channels to downlink
        telemetry port tlmOut

        @ Port to return the value of a parameter
        param get port prmGetOut

        @Port to set the value of a parameter
        param set port prmSetOut

    }
}
