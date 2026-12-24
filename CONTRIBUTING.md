# How we work

1. Create one branch per feature from `main`, for example `control/altitude-hold`.
2. Open a pull request. Merge only when CI is green and one teammate has approved.
3. If the change can affect flight, run the SiL scenarios in MATLAB first and commit the plot and
   summary to `results/`. CI tests only the C++ library, so it cannot catch a bad flight.
4. No new features after 16 January.

## Rules that prevent lost work

- **Only one person edits a `.slx` file at a time.** Git cannot merge them. Say so in the group chat
  before you start, and keep physics, sensors, wind and faults in separate model files.
- **Everyone uses MATLAB R2026b.** A model saved in a newer release does not open in an older one.
- **Changing `skyguard.h` affects all three of us.** Agree first, then change the header,
  `docs/interface.md` and the Simulink bus in the same pull request.
