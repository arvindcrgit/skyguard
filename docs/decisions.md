# Decisions

The three source PDFs in `reference/` disagree. This repository follows the two shorter ones
(*What We Are Building* and *Air Taxi SiL Essentials*).

| Topic | Original proposal | This repository |
|---|---|---|
| Simulation | Python | Simulink, MATLAB R2026b |
| Aircraft | Quadrotor | Eight rotors, so it can lose one motor |
| Main safety case | Sensor fault | Motor failure, plus sensor dropout and low battery |
| Obstacle avoidance | Mandatory | Not built |
| CI | GitLab CI | GitHub Actions, C++ only, so no MATLAB licence is needed |
| Docker, ROS 2 | Target extensions | Last priority, after 12 January |

Add a row here when the team changes direction.
