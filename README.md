# AVIS V1

First-generation prototype of AVIS, a 6-axis robotic arm exploring a lower-cost platform for da Vinci surgical instruments.  This has been built and tested - V2 will inprove on it and will address weight, joint rigidity, gear backlash, and more.
**Note:** AVIS is an experimental engineering prototype. It is not affiliated with or endorsed by Intuitive Surgical, maker of the da Vinci system.

## Project Overview

AVIS V1 was designed, 3D-printed, assembled, wired, programmed and tested. The work spanned mechanical design, CAD, 3D printing, electronics, soldering, wiring, simulation and software.

The original concept was **master-slave control**: a small, human-operated control arm drives a larger robotic arm, which replicates the user's movements. We proved the idea on a small prototype. The full-size V1 was ultimately operated from a control board with potentiometers and joystick-like buttons, and V2 will return to the control-arm approach. We originally wanted to also include a camera to use with vr gogles but never implemented.

The robot mostly worked as we intended, and testing also exposed mechanical limits in weight, rigidity and gear backlash that will all be fixed in the V2 redesign.

## Development Timeline
 
[CAD](#stage-1--cad-design-and-simulation) → [Small-scale prototype](#stage-2--three-axis-masterslave-prototype) → [Electronics and control](#stage-3--full-scale-electronics-and-control) → [Wiring](#stage-4--wiring-and-power-distribution) → [Assembly](#stage-5--full-assembly-and-testing) → [Lessons](#stage-6--lessons-learned-and-v2-direction)


### Stage 1 – CAD Design and Simulation
 
<p align="center">
  <img src="Images/AVIS%20CAD%20leftSide.jpeg" alt="AVIS V1 CAD model, left side" width="35%">
  <img src="Images/AVIS%20CAD%20rightSide.jpeg" alt="AVIS V1 CAD model, right side" width="40%">
</p>
<p align="center"><em>Final V1 CAD design: left and right views</em></p>
 
These renders show the V1 design final in CAD, at the end of the development process. Before reaching it, we spent a lot of time with virtual code simulators, testing motor behavior, developing control logic and learning how to map inputs to motor movements. Once we were confident in the simulations, we moved to physical prototypes.
 
### Stage 2 – Three-Axis Master–Slave Prototype
 
Before building the full-size robot, we tested the orignal master-slave concept on two matching three-axis linear arms:
 
- **Master arm:** potentiometers measured the position of each joint.
- **Slave arm:** stepper motors reproduced those positions.
 
<p align="center">
  <img src="Images/Pot%20Control%20Arm.jpeg" alt="Master arm with potentiometers" width="30%">
  <img src="Images/Prototype%20Arm%20Closed.jpeg" alt="Slave arm, closed" width="30%">
  <img src="Images/Prototype%20Arm%20Extended.jpeg" alt="Slave arm, extended" width="30%">
</p>

<p align="center"><em>Left to right: master arm, slave arm closed, slave arm extended</em></p>
 
We first controlled the stepper motors from a breadboard with three potentiometers. After calibrating the mapping from potentiometer readings to motor positions, and considerable time and work, we had the master and slave arms working together.
 
<p align="center">
  <img src="Images/Prototype%20Arm%20Assembly%20%2B%20Wiring.jpeg" alt="Prototype arm assembly and wiring" width="50%">
</p>
<p align="center"><em>Prototype assembly and wiring</em></p>
 
**[Watch the demo: potentiometers controlling the prototype arm](Images/Demo%20Arm%20With%20Pots%20Controlling.mp4)**
 
The prototype had issues, but it showed us the master-slave control was working enough to attempt the full-size arm.
 
### Stage 3 – Full-Scale Electronics and Control
 
**Control lag.** The stepper motors reacted more slowly than they had in the online simulators. With five steppers, processing and communication caused delay between reading all five pots, and moving all five motors. After finding out delay was he cause of it not working, we redesigned the  wiring to **divide the five motors across three diffrent Arduino boards**, spreading the load and reducing the our delay.
 
**Power.** The original single supply was too weak so we gave each motor its own.
 
**Software.** We were working with stepper drivers that were new to us. Each motor needed its own custom mapping, and we wrote custom code to coordinate the motors, including our own **PID controller from scratch**.
 
### Stage 4 – Wiring and Power Distribution
 
<p align="center">
  <img src="Images/Stepper%20Drivers%20Wiring%20Box.jpeg" alt="Stepper driver wiring and power distribution box" width="50%">
</p>
<p align="center"><em>Custom wiring and power distribution box</em></p>
 
To keep the electronics organized, we designed and 3D printed a dedicated wiring and power box. **GX16 4-pin connectors** link the stepper drivers to the robotic arm, which neatened the cables and simplified conecting the drivers and arduinos to the actual robot.
 
### Stage 5 – Full Assembly and Testing
 
<p align="center">
  <img src="Images/AVIS%20Assembeled%20Without%20Tool.jpeg" alt="Assembled AVIS V1 arm without surgical tool" width="50%">
</p>
<p align="center"><em>Assembled V1 arm -- without the surgical instrument</em></p>
 
We 3D-printed and assembled the full robotic arm. Here, we left out the surgical tool itself. Everything moved properly, showing the mechanical and electronic systems working together. However three large issues were apparent to us.
 
| Limitation | Effect |
|---|---|
| **Weight** | The arm had to be clamped to the table. |
| **Plastic Parts** | Plastic components were too loose causing movement and wore out where the motors spun. |
| **Gear backlash** | Plastic gears had play loosing precision. |
 
### Stage 6 – Lessons Learned and V2 Direction
 
V1 was a successful atempt but it also showed us a lot about what we need to change:
 
- Reduce the overall weight
- Improve rigidity and mechanical strength
- Redesign the gear system
- Return to master-slave control
- Improve the mechanical design
- Improve accuracy
- Add camera and VR compatibility

## Parts List
 
| Part | Quantity |
|---|---|
| Stepper motors with gearboxes | 5 |
| DM320T stepper drivers | 5 |
| Arduino boards | 3 |
| Potentiometers | — |
| GX16 4-pin cables | 5 |
| Jumper wires | — |
| Motor power supplies | Separate units |
| 3D-printed parts | ~2kgs |
| Servos | 4 |
| da Vinci Tools | Separate units |


## Design, Electronics, Wiring, Code
 
The arm is entirely 3D-printed and designed by us. Its gearboxe is not our design; it is a Thingiverse design, credited below. Total weight, gear issues, and joint stiffness were the main mechanical issues.

Three Arduino boards split the control of five stepper motors as well as the surgical tool. The wiring box holds the driver wiring and power in one place kepping it neat and GX16 4-pin connectors conect the drivers to the arm.
 
The control code translates inputs into motor movement:
- Individual mapping for each motor
- Coordination of motors across the system
- A custom coded PID controller to make smooth movements 


## Challenges Faced and Lessons Learned

- **Simulation is not perfect.** What we simulated in sandboxes and online was not perfect. Online is a tool but testing is still needed.
- **Componects limitation.** Ardionos are just too slow. We split the work across three boards. Origanal Nema 17s were too weak.
- **Power must be sized and caculated for motors.** One supply was not for motors.
- **Mechanics limit precision.** Working motors and code still are not perfect becase of flex, play in gears, and plastic conections.



## Future Development – V2
 
V2 is coming. V2 will be a lighter and more rigid arm, better gear system, more accurate movement, master-slave control archetype, and be VR compatible.

## Credits and References
 
- **Gearbox design:** V1's gearbox is not made by us; It is [this design on Thingiverse (thing:6172112)](https://www.thingiverse.com/thing:6172112) by **miyashimon**.
- **da Vinci** is a trademark of Intuitive Surgical.
<br>
<br>
<br>

**Disclaimer:**

<sub> Our project files are linked and code files, but everything may not be perfect. Only two general code files are provided (one for with potentiometers and one for buttons), and some parts may not be exact, as many files have been tweaked repeatedly and the project was developed across many devices. V2 will be fully documented.</sub>
 






