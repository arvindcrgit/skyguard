# Interface between Simulink and the C++ library

**Status: draft. The team must agree it by 27 December.** The definition is
[`skyguard.h`](../flight_software/include/skyguard/skyguard.h). This page explains the choices.

| Topic | Proposal |
|---|---|
| Rate | 250 Hz, one `sg_step` call every 0.004 s |
| Units | SI, radians |
| World frame | North, east, down. Altitude is the negative of the third coordinate |
| Body frame | Forward, right, down |
| Types | Only `double` and `int32_t`, to avoid conversions in Simulink |
| Motor command | 0 (off) to 1 (full thrust) for each of 8 motors |

## Decide together

- [ ] **Attitude:** the draft lets Simulink send a noisy attitude, as an attitude sensor would. That
      saves us writing an attitude estimator in C++. Is that acceptable for the course?
- [ ] **Motor numbering and spin direction:** draw the eight motors, number them 0 to 7, and mark
      which way each one spins. The mixer and the Simulink model must match exactly.
- [ ] **Motor command:** is it a fraction of maximum thrust (draft) or of maximum speed?
- [ ] **Sensor dropout:** when a valid flag is 0, does the reading hold its last value or go to zero?

Simulink must never send the library which motor failed. The library reports what it detected in
`failed_motor`, and the tests compare that with the injected fault.
