# Requirements and tests

Limits come from the project essentials PDF and are **proposals until the team agrees them**.

| ID | Scenario | Passes when | Result |
|---|---|---|---|
| SG-01 | Hover | Altitude stays within 0.5 m | not run |
| SG-02 | Waypoint route | Passes within 2 m of each waypoint | not run |
| SG-03 | Wind gust | Tilt stays below 20° | not run |
| SG-04 | Sensor dropout | Flight stays stable | not run |
| SG-05 | Motor failure | Failure found within 0.2 s, then a safe landing | not run |
| SG-06 | Low battery | Lands with 10% charge left | not run |

Still to define with numbers: "stable" in SG-04, "safe landing" in SG-05 (for example touchdown speed
and tilt), and the gust strength in SG-03.
