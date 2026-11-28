# Smart 3-Floor Elevator Control System

**Course:** Introduction to Mechatronics (MEC 232), 2025/2026
**University:** Benha University, Faculty of Engineering, Mechanical Engineering Department (Mechatronics)
**Supervisor:** Dr. Mohamed Osama

A 3-floor elevator model controlled by an **Arduino Uno**, with a PWM-driven DC motor, IR sensors for floor detection, push buttons for floor calls, and a 7-segment display driven through an **IC 7447** BCD decoder.

## Team
- Salma Ahmed El-sayed Hafez
- Somaya Ebrahim Abdelhamid
- Maryam Amr Soliman
- Menna Mohamed Abdelaziez

## Hardware
| Component | Arduino pins |
|---|---|
| 7447 BCD inputs (A, B, C, D) | 2, 3, 4, 5 |
| IR sensors (floors 1, 2, 3) | 6, 7, 8 |
| Push buttons (floors 1, 2, 3) | 12, 13, 9 |
| Motor PWM (up / down) | 10 / 11 |

## Repository structure
```
code/intro_project/   Arduino sketch (intro_project.ino)
simulation/           Proteus simulation project (.pdsprj)
docs/                 Final report (PDF) and calculations (DOCX)
media/images/         Photos of the prototype
media/video/          Demo video
```

## How to run
1. Open `code/intro_project/intro_project.ino` in the Arduino IDE.
2. Select **Arduino Uno** and the correct port, then upload.
3. Wire the circuit according to the pin table above.
4. (Optional) Open the Proteus file in `simulation/` to test the circuit virtually.

## Documentation
See `docs/Elevator_Report_Final.pdf` for the full report (mechanical design, electronics, control logic, testing).
