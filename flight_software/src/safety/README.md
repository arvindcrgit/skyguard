# Safety (role C)

Compares the measured motion with the commanded motion to find a dead motor, tells the mixer which
motor to leave out, and switches to an emergency landing. Also handles sensor dropout and low
battery. The library must work out the failure itself: Simulink never sends it the fault.
