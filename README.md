# SkyGuard

C++17 flight software for a simulated eight-rotor air taxi concept. It flies a short route in
Simulink, detects a motor failure in flight, shares the thrust among the other seven motors and
lands safely. Everything runs in simulation (software-in-the-loop, SiL). There is no hardware.

RWU Embedded Control Seminar and Lab, three-person team. **Due 20 January 2027.**

> **Status:** starter repository. The C++ library builds and its interface is tested, but it
> commands zero thrust. No control, navigation, safety logic or Simulink model exists yet.

## How it fits together

```
 route ──► C++17 library ───── motor commands ────► Simulink model ◄── fault injection
           control                                  physics, wind,
           navigation     ◄──── sensor readings ─── sensors, battery
           safety
                        one exchange every 4 ms (250 Hz)
```

The library and the model only meet at one C header:
[`skyguard.h`](flight_software/include/skyguard/skyguard.h), explained in
[docs/interface.md](docs/interface.md).

## Folders

| Folder | What goes in it | Owner |
|---|---|---|
| `flight_software/src/control` | Attitude and altitude control, motor mixer | A |
| `flight_software/src/navigation` | Take-off, waypoint route | A |
| `flight_software/src/safety` | Failure detection, safe landing | C |
| `flight_software/src/api` | C interface that Simulink calls | C |
| `flight_software/tests` | GoogleTest unit tests | whoever writes the code |
| `simulink/` | Vehicle model, wind, sensors, fault switch, SiL scenarios | B |
| `docs/` | Plan, interface, requirements, source PDFs | all |
| `results/` | Plots and pass/fail summaries from SiL runs | C |
| `report/` | Project report and demo video notes | all |
| `extras/` | Docker and ROS 2, only after the 12 January goal | later |

## Get started

You need Git, CMake 3.20 or newer, a C++17 compiler, and MATLAB R2026b with Simulink.

1. Clone the repository.
2. In MATLAB, open the repository folder and check your laptop:

   ```matlab
   addpath("simulink/scripts")
   check_setup
   ```

3. Build and test the C++ library in a terminal (no MATLAB needed):

   ```
   cmake -S . -B build
   cmake --build build --config Release
   ctest --test-dir build -C Release --output-on-failure
   ```

Then read [docs/plan.md](docs/plan.md) for your first tasks and
[CONTRIBUTING.md](CONTRIBUTING.md) for how we work.
