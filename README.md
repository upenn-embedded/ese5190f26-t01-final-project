# Final Project

**Team Number:**
01

**Team Name:**
Houston, we have a problem.

| Team Member Name | Email Address                 |
|------------------|-------------------------------|
| Graham Hirsch    | <gghh@engineering.upenn.edu>    |
| Caitlin Ross     | <caiross@engineering.upenn.edu> |
| Zeno Dancanet    | <zenod@engineering.upenn.edu>   |

**GitHub Repository URL:**
<https://github.com/upenn-embedded/ese5190f26-t01-final-project>

**GitHub Pages Website URL:** [for final submission]*

## Final Project Proposal

### 1. Abstract

Our project is a rocket stabilization system that uses an IMU to detect changes in the rocket’s position and orientation. The rocket will consist of a nose cone, a cylindrical body and four fins, each controlled by individual servo motors. When the rocket is tilted, the IMU will measure the acceleration and angular velocity and the ATMega will use these measurements to adjust the fins. A button will change the mode of operation of the fins. The system will communicate with a laptop through Bluetooth to display IMU measurements, and the desired fin positions.

### 2. Motivation

Within the world of amateur rocketry, there is seldom a widely available system to control a rocket in flight. Manufacturing variations during fin construction can cause unwanted flight characteristics such as excessive rolling or deviations from the expected flight path, both of which can cause adverse effects to the mission. Within the northeastern United States, where altitude ceilings and recovery radii remain lower and smaller than their western counterparts, the use case for a control system to stabilize and guide a rocket to a desired point at apogee such that the eventual landing location can be controlled is particularly compelling. Furthermore, some particular launch sites have unique hazards within the recovery zone such as roads, power lines, or waterways. Once again, there is immense value in having a deterministic way of avoiding such hazards.

### 3. System Block Diagram

![System Block Diagram](proposal_images/system_block_diagram.png)

### 4. Design Sketches

**(Sketch 1): An overview of the final demo product including canards.**

![Sketch 1](proposal_images/openrocket_overview.png)

**(Sketch 2): Fin and servo Solidworks assembly**

![Sketch 2](proposal_images/servo_fin_mate.PNG)

**(Sketch 3): Fin and Servo mounting config**

![Sketch 3](proposal_images/servo_fin_interface.PNG)

### 5. Software Requirements Specification (SRS)

**5.1 Definitions, Abbreviations**

IMU: Inertial Measurement Unit

PWM: Pulse Width Modulation

I2C: Inter-Intergrated Circuit

ADC: Analog to Digital Converter

**5.2 Functionality**

| ID      |                                                                                                 Description                                                                                                 |
|---------|:-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------:|
| SRS-01  | The software shall use PWM to send pulses to each individual servo motor every 20 milliseconds.                                                                                                             |
| SRS-02  | The software shall switch between manual and automatic mode when the user presses the button.                                                                                                               |
| SRS-03  | Angular velocity shall be calculated by reading the LSM6D50 outputs through I2C communication every 20 milliseconds.                                                                                        |
| SRS-04  | In automatic mode, the software shall calculate the desired positions of the four fins based on the measured gyroscope and accelerometer data every 20 milliseconds.                                        |
| SRS-05  | In manual mode the software shall measure the voltages of the potentiometer using the ADC every 20 milliseconds. It shall then calculate the desired positions of the four canards based on these readings. |
| SRS-06  | The software shall transmit IMU measurements, and the desired canard positions to the laptop through Bluetooth at a 9600 baud rate.                                                                         |
| SRS-07  | Computer should display a vectorized example of the rocket's orientation in space.                                                                                                                           |

### 6. Hardware Requirements Specification (HRS)

**6.1 Definitions, Abbreviations**

MCU - Microcontroller Unit

IMU - Inertial Measurement Unit

I2C - Inter-Intergrated Circuit

USART - Universal Synchronous/Asynchronous Receiver Transmitter

**6.2 Functionality**

| ID      |                                                                                                                   Description                                                                                                                   |
|---------|:-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------:|
| HRS-01  | The MCU will drive 4 electronic motors using PWM updating at 50Hz. They’ll be able to travel 45° offcenter.                                                                                                                                     |
| HRS-02  | The system will include an LSM6D50 using I2C to communicate with the MCU to estimate the orientation of the rocket's body.                                                                                                                               |
| HRS-03  | The MCU will then communicate with a PC via a bluetooth module over USART1 at a baud of 9600.                                                                                                                                                   |
| HRS-04  | All devices will be powered by a battery supply, using power regulation to supply 5V to our MCU.                                                                                                                                                          |
| HRS-05  | There will be a button on the rocket that changes the mode from being controlled by the IMU vs. a manual mode. The manual mode will be controlled by a linear slider that sets the position of the canards. An LED will indicate selected mode. |
| HRS-06  | Entire structure will then be self-contained. All electronics mounted inside of the rocket.                                                                                                                                                     |

### 7. Bill of Materials (BOM)

For an up to date list, please check the below link.

<https://docs.google.com/spreadsheets/d/1Jl1xVF6mrS4WouteFimmm5RiYuiz2U0vv0Pc9HHv7-8/edit?gid=0#gid=0>

### 8. Final Demo Goals

Be able to successfully actuate motors both in a manual control and IMU control mode. Can transmit information about its position in space in real time through a bluetooth module connected to a laptop.

### 9. Sprint Planning

| Milestone | Functionality Achieved | Distribution of Work |
| ---------- | ---------------------- | -------------------- |
| Sprint #1 | Establish MCU and IMU communication using I2C. Demonstrate that the code reads IMU measurements, slider position, and button presses. | ZD, GH, CR |
| Sprint #2 | Control all servo motors using the slider. Read the slider using ADC and implement manual fin controls. | ZD, GH, CR |
| MVP Demo | Implement automatic fin control based on IMU measurements. Use the button to switch between automatic and manual modes and transmit data via Bluetooth. | ZD, GH, CR |
| Final Demo | Mechanically integrate all parts into a single unit. Full control functionality shall be achieved. | ZD, GH, CR |

**This is the end of the Project Proposal section. The remaining sections will be filled out based on the milestone schedule.**

## Sprint Review #1

### Last week's progress

We completed the following tasks

- Connected the IMU to the ATmega328PB using PC4 (SDA) and PC5 (SCL)
- Initialized the IMU and established communication with the MCU
- Created a state vector to store the six accelerometer and gyroscope measurements
- Implemented functions to read imu (void_readIMU), to calculate pitch and roll (void_Orientation) and convert gyroscope measurements into angular velocity (void_AngularVelocity)

### Current state of project

We completed the following requirements

**SRS-03:** Angular velocity shall be calculated by reading the LSM6D50 outputs through I2C communication every 20 milliseconds.

![Scope Screenshot](sprint_images/sprint_1_srs-03.jpg)

This was verified by toggling a pin on the MCU every time data was read and measuing the frequency at which the pin was toggled. Please excuse the humorous photo.

**HRS-02:** The system will include an LSM6D50 using I2C to communicate with the MCU to estimate the orientation of the rocket's body.

![Terminal Output](sprint_images/Sprint_1.png)

### Next week's plan

In the following week (11/16 - 11/20) we want write the motor drivers and have the motors respond to the IMU information which we have sucessfully aquired and processed this week. We would like the motors to respond, even if not up to spec quite yet, to the changes in IMU orientation. Furthermore, moving towards HRS-06, the internal alignment components 3D printed parts will be manufactured although the whole assembly will not get mounted to the fiberglass housing yet. Additionally, moving towards HRSZ-05, we will configure the MCU to read a voltage from a linear resitive slider.

## Sprint Review #2

### Last week's progress

We completed the following tasks:

- Wrote drivers for I2C, IMU, ADC, and motors
- Verified that these drivers work and that the IMU can control all 4 motors at once
- Connected a potentiometer to PINC0, verified that we can discretely control fins in manual mode
- Verified communication between ATMEGA328PB, ESP32, and computer through the serial port

### Current state of project

We completed the following requirements

**SRS-04** In automatic mode, the software shall calculate the desired positions of the four fins based on the measured gyroscope and accelerometer data every 20 milliseconds.
**SRS-05** In manual mode the software shall measure the voltages of the potentiometer using the ADC every 20 milliseconds. It shall then calculate the desired positions of the four canards based on these readings.

**HRS-01:** The MCU will drive 4 electronic motors using PWM updating at 50Hz. They’ll be able to travel 45° off center.

Below is an image showing the state of the project in it's deconstructed state.

![Sprint 2 Progress](sprint_images/sprint2.jpg)

### Next week's plan

In the following week (11/23-11/25) we will work towards our MVP. This includes adding the additional mechanical pieces of system to prepare for mounting inside the rocket as well as establishing a reliable communication link to the rocket wirelessley to display the fin positions on our laptop (base station) screen. Furthermore, we can begin connecting our battery to supply auxiliary power to the servo motors though this is not a requirement until our final demo. Finally, we will add a button to toggle between IMU and slider modes on the rocket.

## MVP Demo
The MVP successfullly demonstrated manual and automatic servo control with push-button mode switching, an LED mode indication, and wireless Bluetooth IMU telemetry. We saw accurate pitch and roll measurements and the servos responding correctly to the IMU orientation. The ADC readings corresponded correctly with the slider position and in manual mode, controlled the servo positions. The pushbutton switched between manual and automatic mode, with an LED indicator when in manual mode. Live IMU data was recieved in Python via Bluetooth on our laptop. A new system block diagram was created and demo was completed. The next steps include verifying the timing requirements for our system, completing the mechanical assembly, and creating a telemetry interface with the Bluetooth data.

![Block diagram 2](New_block.png)

## Final Report

Don't forget to make the GitHub pages public website!
If you’ve never made a GitHub pages website before, you can follow this webpage (though, substitute your final project repository for the GitHub username one in the quickstart guide):  [https://docs.github.com/en/pages/quickstart](https://docs.github.com/en/pages/quickstart)

### 1. Video

### 2. Images

### 3. Results

#### 3.1 Software Requirements Specification (SRS) Results

#### 3.2 Hardware Requirements Specification (HRS) Results

### 4. Conclusion

## References
