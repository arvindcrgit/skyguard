# Simulink (role B)

| Folder | Contents |
|---|---|
| `models/` | `.slx` files: one for the SiL loop, with vehicle, sensors, wind and faults as separate referenced models |
| `params/` | MATLAB scripts with mass, inertia, arm length, motor and battery values |
| `scenarios/` | One script per test flight: route, wind, and when a motor or sensor fails |
| `tests/` | MATLAB tests that run each scenario and check the limits in `docs/requirements.md` |
| `viewer/` | 3D view for the demo video |
| `scripts/` | `check_setup.m` checks a laptop, `build_library.m` builds the C++ library |

## Calling the C++ library

Use a **C Function** block. Unlike C Caller, it has separate start and output code, which this
library needs:

- Start code: `sg_init();` then `sg_set_route(...)`.
- Output code: fill an `SgInput`, call `sg_step(&input, &output)`, and copy the result out.
- Sample time: `0.004` seconds.

In Model Settings, under Simulation Target, add the header `skyguard/skyguard.h`, the include folder
`flight_software/include`, and the library that `build_library` reports. This has not been tried in
MATLAB yet, so expect to adjust it and correct this page.

Build the library with the same compiler that `check_setup` shows for MATLAB. Rebuild it after every
C++ change, otherwise the simulation keeps flying the old code.

MathWorks pages:
[C Function blocks](https://www.mathworks.com/help/simulink/ug/call-and-integrate-external-c-algorithms-into-simulink-using-c-function-blocks.html),
[choosing a custom block](https://www.mathworks.com/help/simulink/ug/comparison-of-custom-block-functionality.html),
[supported compilers](https://mathworks.com/support/requirements/supported-compilers.html).
