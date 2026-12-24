# Plan to 20 January 2027

| By | Goal | A: Control | B: Simulation | C: Safety and test |
|---|---|---|---|---|
| 27 Dec | Interface agreed, CI green | Motor layout and mixer sketch | Vehicle values in `params/` | Lead the interface decisions |
| 1 Jan | Simulink calls the library in a closed loop | Mixer with unit tests | Vehicle model without wind | C Function block calls `sg_step` |
| 6 Jan | Hover in SiL. **If not, drop all extras** | Attitude and altitude control | Sensors with noise | Hover test SG-01 |
| 9 Jan | Three-waypoint route | Waypoint navigation | Wind and battery | Tests SG-02 and SG-03 |
| 12 Jan | Safe landing with one motor out | Seven-motor mixer | Motor and sensor fault switch | Failure detection, landing, SG-05 |
| 16 Jan | All tests pass, features frozen | Tuning | 3D view | SG-04, SG-06, test report |
| 20 Jan | Submit | Report | Demo video | Report and results |

## Who is who

| Role | Name | GitHub login |
|---|---|---|
| A: Control | to be decided | |
| B: Simulation | to be decided | |
| C: Safety and test | to be decided | |

## Open before we rely on it

- [ ] The professor approves the topic and the Simulink with C++ architecture. The email in the
      original proposal describes Python with C++, so rewrite it before sending.
- [ ] `check_setup` shows OK on all three laptops.
- [ ] Roles are assigned.
