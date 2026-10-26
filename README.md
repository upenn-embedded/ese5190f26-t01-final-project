# Final Project


**Team Number:**
01


**Team Name:**


| Team Member Name | Email Address                 |
|------------------|-------------------------------|
| Graham Hirsch    | gghh@engineering.upenn.edu    |
| Caitlin Ross     | caiross@engineering.upenn.edu |
| Zeno Dancanet    | zenod@engineering.upenn.edu   |


**GitHub Repository URL:**
https://github.com/upenn-embedded/ese5190f26-t01-final-project


**GitHub Pages Website URL:** [for final submission]*


## Final Project Proposal


### 1. Abstract

Our project is a rocket stabilization system that uses an IMU to detect changes in the rocket’s position and orientation. The rocket will consist of a nose cone, a cylindrical body and four fins, each controlled by individual servo motors. When the rocket is tilted, the IMU will measure the acceleration and angular velocity and the ATMega will use these measurements to adjust the fins. A photoresistor will enable or disable the fin movement based on surrounding light. The system will communicate with a laptop through Bluetooth to display IMU measurements, photoresistor readings and the desired fin positions.

### 2. Motivation

TEST

Within the world of amateur rocketry, there is seldom a widely available system to control a rocket in flight. Manufacturing variations during fin construction can cause unwanted flight characteristics such as excessive rolling or deviations from the expected flight path, both of which can cause adverse effects to the mission. Within the northeastern United States, where altitude ceilings and recovery radii remain lower and smaller than their western counterparts, the use case for a control system to stabilize and guide a rocket to a desired point at apogee such that the eventual landing location can be controlled is particularly compelling. Furthermore, some particular launch sites have unique hazards within the recovery zone such as roads, power lines, or waterways. Once again, there is immense value in having a deterministic way of avoiding such hazards.

TEST

### 3. System Block Diagram


### 4. Design Sketches


### 5. Software Requirements Specification (SRS)


**5.1 Definitions, Abbreviations**


IMU: Inertial Measurement Unit

PWM: Pulse Width Modulation

I2C: Inter-Intergrated Circuit
 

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
| HRS-04  | All devices will be powered by a battery supply, using an LDO to supply 5V to our MCU.                                                                                                                                                          |
| HRS-05  | There will be a button on the rocket that changes the mode from being controlled by the IMU vs. a manual mode. The manual mode will be controlled by a linear slider that sets the position of the canards. An LED will indicate selected mode. |
| HRS-06  | Entire structure will then be self-contained. All electronics mounted inside of the rocket.                                                                                                                                                     |


### 7. Bill of Materials (BOM)


| Subsystem  | Part Description                                | Manufacturer | MFR P/N | Qty. | Unit Cost | Total Cost | Status |
|------------|-------------------------------------------------|--------------|---------|------|-----------|------------|--------|
| Mechanical | 5in Diameter Nosecone (Von-Karmann) and Coupler | Wildman      |         |      |           |            |        |
| Mechanical | 5in Diameter Upper Body Tube (30in length)      | Wildman      |         |      |           |            |        |
| Electrical | ATMega328PB Development Board                   |              |         |      |           |            |        |
| Electrical | IMU & Gyroscope Breakout Board                  |              |         |      |           |            |        |
| Controls   | Servos                                          | Deegoo-FPV   |         |      |           |            |        |
| Controls   | Servo Horns                                     | N/A          |         |      |           |            |        |
| Electrical | Bluetooth Module                                |              |         |      |           |            |        |
|            |                                                 |              |         |      |           |            |        |

### 8. Final Demo Goals




### 9. Sprint Planning


| Milestone  | Functionality Achieved | Distribution of Work |
| ---------- | ---------------------- | -------------------- |
| Sprint #1  |                        |                      |
| Sprint #2  |                        |                      |
| MVP Demo   |                        |                      |
| Final Demo |                        |                      |


**This is the end of the Project Proposal section. The remaining sections will be filled out based on the milestone schedule.**


## Sprint Review #1


### Last week's progress


### Current state of project


### Next week's plan


## Sprint Review #2


### Last week's progress


### Current state of project


### Next week's plan


## MVP Demo


## Final Report


Don't forget to make the GitHub pages public website!
If you’ve never made a GitHub pages website before, you can follow this webpage (though, substitute your final project repository for the GitHub username one in the quickstart guide):  [https://docs.github.com/en/pages/quickstart](https://docs.github.com/en/pages/quickstart)


### 1. Video


### 2. Images


### 3. Results


#### 3.1 Software Requirements Specification (SRS) Results


| ID     | Description                                                                                               | Validation Outcome                                                                          |
| ------ | --------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------- |
| SRS-01 | The IMU 3-axis acceleration will be measured with 16-bit depth every 100 milliseconds +/-10 milliseconds. | Confirmed, logged output from the MCU is saved to "validation" folder in GitHub repository. |


#### 3.2 Hardware Requirements Specification (HRS) Results


| ID     | Description                                                                                                                        | Validation Outcome                                                                                                      |
| ------ | ---------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------- |
| HRS-01 | A distance sensor shall be used for obstacle detection. The sensor shall detect obstacles at a maximum distance of at least 10 cm. | Confirmed, sensed obstacles up to 15cm. Video in "validation" folder, shows tape measure and logged output to terminal. |
|        |                                                                                                                                    |                                                                                                                         |


### 4. Conclusion




## References




