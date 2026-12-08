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

![Block diagram 2](verification_schematic_images/New_block.png)

## Final Report

Don't forget to make the GitHub pages public website!
If you’ve never made a GitHub pages website before, you can follow this webpage (though, substitute your final project repository for the GitHub username one in the quickstart guide):  [https://docs.github.com/en/pages/quickstart](https://docs.github.com/en/pages/quickstart)

### 1. Video

### 2. Images

### 3. Results

#### 3.1 Software Requirements Specification (SRS) Results


The final prototype was evaluated against the seven software requirements established during the project proposal. SRS-01, SRS-02, and SRS-07 were selected for formal validation, while the remaining requirements were evaluated based on the observed functionality of the final system.

| ID | Requirement | Testing Procedure | Results | Evidence |
| --- | --- | --- | --- | --- |
| **SRS-01** | Generate PWM pulses for each servo motor every 20 ms. | An oscilloscope was used to measure the period and frequency of the PWM signals generated by the ATmega. | A period of 20 ms, corresponding to 50 Hz, was verified during Sprint 1. | ![Oscilloscope Capture](sprint_images/sprint_1_srs-03.jpg) |
| **SRS-02** | Switch between manual and automatic mode when the user presses the button. | The button was pressed to switch modes. The slider was adjusted in manual mode, and the rocket was tilted in automatic mode. | The system successfully switched between operating modes and adjusted the fins based on the selected input. | Add video from Zeno. |
| SRS-03 | Calculate angular velocity using IMU measurements through I2C every 20 ms. | Not selected for formal validation. | Angular velocity calculations were successfully implemented. However, we determined that pitch and roll provided sufficient information for automatic fin control, so angular velocity was not needed in the final design. | — |
| SRS-04 | Calculate the desired positions of the four fins using gyroscope and accelerometer data every 20 ms in automatic mode. | Not selected for formal validation. | Automatic fin control was successfully implemented using pitch and roll calculated from accelerometer measurements. The final implementation did not incorporate gyroscope measurements. | — |
| SRS-05 | Read the potentiometer voltage using the ADC every 20 ms and calculate the desired canard positions in manual mode. | Not selected for formal validation. | The 10-bit ADC converted the B10K slider voltage into values between 0 and 1023, which were mapped to fin angles between −45° and +45°. A deadband was implemented around the center position to prevent unwanted fin movement. | — |
| SRS-06 | Transmit IMU measurements and desired canard positions to the laptop through Bluetooth at 9600 baud. | Not selected for formal validation. | USART1 communication between the ATmega328PB and ESP32-S3 operated at 9600 baud. A separate serial interface operated at 115200 baud for debugging. Pitch and roll were transmitted to the laptop through BLE. The original requirement was worded incorrectly, as BLE communication itself does not use a UART baud rate. Transmission of desired canard positions was not confirmed. | — |
| **SRS-07** | Display a vectorized representation of the rocket's orientation in space on the computer. | The rocket was connected to a laptop through Bluetooth and tilted in different directions. The displayed orientation data and corresponding fin movements were observed. | The computer successfully displayed real-time pitch and roll measurements along with a visual representation of the fin control system. As the rocket's orientation changed, the displayed data updated accordingly, demonstrating successful communication between the rocket and the laptop. | ![Orientation and Fin Control Display](SRS07.jpeg) |

#### 3.2 Hardware Requirements Specification (HRS) Results

The final prototype was evaluated against the six hardware requirements established during the project proposal. HRS-01, HRS-02, and HRS-04 were selected for formal validation, while the remaining requirements were evaluated based on the functionality of the final product.

| ID | Requirement | Testing Procedure | Results | Evidence |
| --- | --- | --- | --- | --- |
| **HRS-01** | Drive four servo motors using PWM at 50 Hz with a range of motion of ±45°. | The PWM period was measured using an oscilloscope during Sprint 1. The fins were commanded to their maximum positive and negative positions to demonstrate their range of motion. | Four servo motors were successfully controlled using Timer 1 and Timer 3 on the ATmega328PB. Four individual PWM outputs were configured to operate at 50 Hz, with desired fin angles between −45° and +45°. | Add two pictures demonstrating 45° displacement. |
| **HRS-02** | Use an LSM6DSO IMU communicating through I2C to estimate the rocket's orientation. | The rocket was tilted in different directions while the IMU measurements and calculated orientation values were monitored. | I2C communication was successfully established using SDA and SCL. Accelerometer measurements were used to calculate pitch and roll, which served as inputs to the automatic fin control system. | ![IMU Data](IMU%20data.png) |
| HRS-03 | Communicate with a PC through a Bluetooth module using USART1 at 9600 baud. | Not selected for formal validation. | The ATmega328PB communicated with the ESP32-S3 through USART1 at 9600 baud. A logic level shifter accommodated the different operating voltages. The ESP32-S3 transmitted orientation data to the laptop through BLE. A separate serial interface operating at 115200 baud was used for debugging. | — |
| **HRS-04** | Power all devices using a battery supply and provide a regulated 5 V supply to the MCU. | The electronic components were connected to battery packs to evaluate operation independently of an external wired power source. | Battery packs were incorporated into the system to support portable operation. |
| HRS-05 | Include a mode selection button, linear slider for manual control, and LED to indicate the selected mode. | Not selected for formal validation. | The push button allowed the user to switch between operating modes. The B10K slider controlled fin positions between −45° and +45° in manual mode, and the LED indicated the selected mode. | — |
| HRS-06 | Mount all electronic components inside a self-contained rocket structure. | Not selected for formal validation. | Originally, we planned to mount all electronics inside the rocket. However, during assembly and testing, we noticed inconsistent IMU data and difficulties switching out of manual mode. After troubleshooting, we found that the long wires between the IMU and microcontroller were causing issues with I2C communication. Shortening the wires resolved these issues. Since the original mechanical design required longer wires, we decided to mount the electronics externally. This allowed us to maintain the intended functionality of the rocket and made troubleshooting easier. Therefore, this requirement was partially met. | — |

#### 3.3 Requirements Validation Summary

A total of 13 requirements were established during the project proposal. Six requirements were selected for formal validation, including three software requirements and three hardware requirements.

| Requirement | Status | Selected for Formal Validation |
| --- | --- | --- |
| SRS-01 – PWM Generation | Achieved during Sprint 1 | Yes |
| SRS-02 – Mode Switching | Achieved | Yes |
| SRS-03 – Angular Velocity | Implemented but not used in final design | No |
| SRS-04 – Automatic Control | Achieved | No |
| SRS-05 – Manual Control | Achieved | No |
| SRS-06 – Bluetooth Transmission | Achieved | No |
| SRS-07 – Computer Display | Achieved | Yes |
| HRS-01 – Servo Actuation | Demonstrated | Yes |
| HRS-02 – IMU Communication | Achieved | Yes |
| HRS-03 – Bluetooth Hardware | Achieved | No |
| HRS-04 – Battery Power | Achieved  | Yes |
| HRS-05 – User Interface | Achieved | No |
| HRS-06 – Mechanical Integration | Partially achieved | No |

### 4. Conclusion

Once we had finished installing the motors, IMU (intertial measurement unit), and strapping the extra electronics to the side of the rocket, being able to control our fins with the slider in manual mode, then clicking a button and seeing the fins automatically correct themselves based off of the IMU's position, filled us with a sense of accomplishment we weren't expecting. We are incredibly proud of how this project turned out, as well as how well we worked as a team to get this done.

We learned a lot. Between writing I2C, USART, motor, and IMU drivers, to learning how to effectively troubleshoot communication signals and process orientation data, this whole month kept us busy. Less technically but more philisophically, we learned how to roll with the punches, think on our feet, and work quickly. Much of our success comes back to how we worked as a team.

What went well?

- We worked well as a team, splitting up work evenly and holding each other accountable for the work that we were doing.
- We tested individual components and sections of the system before combining them into the final system
- We successfully met our Sprint and MVP deadlines and allowed us to focus on integration and troubleshooting on our final week
- We knew when to push to add features that are worthwhile and knowing when to hold back.

What accomplishments are you proud of?

- We displayed the real-time orientation data on a laptop through Bluetooth
-We overcame unexpected hardware and software issues before the final demonstration
- Writing the external interrupt for the IMU. Following through with every hardware and software requirement we set out to accomplish (within reason)

What did you learn/gain from this experience?

- We earned that the length of I2C communcation wiring ACTUALLY matters. When it's said in class you kind of don't have any concept for what the limited length is, now we do. 
On a serious note, we gained exposure to writing drivers for different devices, understanding how to search a massive datasheet for specific information that we need. We also gained experience using oscilloscopes and serial monitors to identify issues and debug code.

Did you have to change your approach?

- Originally, we thought that all team members would touch every part of this project. Due to conflicting schedules, interest in some parts of the project over others, and practical experience, this quickly became infeasible, so we pivotted to splitting the remaining work evenly between machining the rocket, writing the motor/IMU drivers, and handling the bluetooth communication. This allowed each member to focus on their own subfield and surprisingly made it easier come together and combine all of our work to create a functioning product.
Originally, we planned to use both the gyroscope and accelerometer measurements but determined that pitch and roll from the accelerometer were sufficient.
We also changed the mechanical design from internally mounted electronics to externally mounted electronics.

What could have been done differently?

- We realized close to the due date that we were not meeting one of the topic requirements (power management) that we set out to originally accomplish. It became apparent that this would be too difficult to try and implment so we needed to pivot and meet a different requirement. This is when implementing an ISR was floated around. While still working towards finishing the project, we tasked one team memeber with trying to work on this. It ended up all working out, and adding the ISR implemented a feature that was visibly more interesting than any sort of power management could have been, however, it would have saved us a lot of time and energy if we had caught this sooner.


Did you encounter obstacles that you didn’t anticipate?

- One obstacle that we had to deal with was balancing neatness with a finished working product. This specifically became troublesome while wiring the MCU to both the IMU and motors. We wanted to keep all of the electronics self contained inside the body of the rocket, but this made it increasingly difficult to troubleshoot once we had everything wired up. There seemed to be a lag in communication between turning the rocket and the motors response as well as in going between manual and automatic mode. Taking the electronics out and taping them to the side of the rocket made it much easier to troubleshoot and we quickly realized that the response timing issue was due to the length of the wires connecting the IMU to the ATMEGA328PB. Even one extension wire caused some delay issues. Shortening the length of these wires while increasing the SCL clock from 100k to 400k fixed these communcation issues and had it responding at the same rate as when we tested the motors on the bench.

What could be the next step for this project?

A cool next step (in the far future) would be actually trying to launch this rocket and see how it performs in real time.
Another thing we could do is improve the orientation estimation by combining accelerometer and gyrocscope measurmeents. Additionally, we could measure battery life and improve our power system.
## References


