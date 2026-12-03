# Final Project

**Team Number: 31**

**Team Name: HeartWare**

| Team Member Name | Email Address                  |
| ---------------- | ------------------------------ |
| Bryan Chen       | byxchen@engineering.upenn.edu  |
| Matt Hudson      | mrhudson@engineering.upenn.edu |
| Jimmy Qiu        | boyuanq2@engineering.upenn.edu |

**GitHub Repository URL:** https://github.com/upenn-embedded/mattjimmybryan

**GitHub Pages Website URL:** https://upenn-embedded.github.io/mattjimmybryan/

## Final Project Proposal

### 1. Abstract

In this project, we aim to develop a portable electrocardiogram (ECG) monitor using the ATmega328PB, peripheral circuitry and an LCD display for user interaction. The ECG signals will be acquired through surface electrodes, amplified using an instrumentation amplifier, and accompanied by signal filtering techniques to extract electrical cardiac activity. The LCD will continuously display the QRS complex while calculating the beats per minute (BPM). Additional features will include battery powered operation, audible alert when abnormal heart rates are detected, and LEDs to indicate device status (on or off). The final design will integrate hardware and software codesign and analog to digital signal conversion to provide real-time visualization of the user's cardiac health and basic information.

### 2. Motivation

Cardiovascular disease remains a major public health concern, affecting ~131 million Americans in 2026. However, despite its prevalence, cardiac care and treatments impose significant financial boundaries, with procedures for implantable devices such as pacemakers costing between $6,400 and $17,700. The steep cost paired with the large affected demographic make accessible technologies even more necessary in improving awareness and health of the greater population. Our project aims to address these needs by developing a low cost and portable medical device for real time display of a user's current cardiovascular health. By combining inexpensive electrical components with embedded firmware we can provide access to those who may be concerned about their health with a significantly smaller financial risk. While our device will not be able to replace professional equipment, or clinical care, it represents an opportunity to explore how engineering techniques can create an affordable device to provide basic information and create a larger understanding to the general population.

Source: [2026 Heart and Stroke Statistics Fact Sheet](https://www.heart.org/-/media/PHD-Files-2/Science-News/2/2026-Heart-and-Stroke-Stat-Update/At-A-Glance/2026-Stats-Update-Fact-Sheet-At-A-Glance-Statistics_final.pdf?sc_lang=en&utm_source=chatgpt.com)

### 3. System Block Diagram

![1792942552693](image/README/1792942552693.png)

**Technical Topics Covered**

Our project will incorporate at least three advanced technical topics from ESE 5190:

1. **Noise Filtering and Signal Conditioning:** Amplification and filtering of ECG signals.
2. **Timers and Interrupts:** Timer-driven ADC sampling to acquire ECG signals, and manage buzzer, LED, and GPIOs.
3. **Digital Signal Processing:** R-peak detection and R–R interval calculations to determine heart rate in BPM.

### 4. Design Sketches

![1792942565653](image/README/1792942565653.png)

![ESE 5190 project sketch](ESE5190Sketch.png)

### 5. Software Requirements Specification (SRS)

**5.1 Definitions and Abbreviations**

| Term          | Definition                                                                                                                                                                                           |
| ------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| SRS           | Software Requirements Specification: defines required firmware behavior and how it will be validated.                                                                                                |
| Firmware      | Software running on the ATmega328PB that controls ECG sampling, signal processing, the display, and user interaction.                                                                                |
| ADC           | Analog-to-digital converter: the ATmega328PB peripheral that converts the conditioned ECG voltage into digital samples.                                                                              |
| ECG           | Electrocardiogram: a recording of the heart's electrical activity.                                                                                                                                   |
| HR            | Heart rate: the number of heartbeats per minute.                                                                                                                                                     |
| BPM           | Beats per minute: the unit used to report heart rate.                                                                                                                                                |
| QRS Complex   | The portion of an ECG waveform associated with ventricular depolarization.                                                                                                                           |
| R Peak        | A prominent peak within the QRS complex used to identify a heartbeat.                                                                                                                                |
| Hz            | Hertz: one cycle or event per second, used to express sampling rates, display refresh rates, and buzzer frequencies.                                                                                 |
| Sampling Rate | The number of analog signal measurements acquired per second, expressed in hertz (Hz).                                                                                                               |
| Refresh Rate  | The number of display updates per second, expressed in hertz (Hz).                                                                                                                                   |
| LCD           | Liquid crystal display: the screen used to show the ECG waveform, BPM, and device messages.                                                                                                          |
| LED           | Light-emitting diode: the indicator used to show device status.                                                                                                                                      |
| UI            | User interface: the buttons, display, and indicators used to interact with the device.                                                                                                               |
| UART          | Universal Asynchronous Receiver/Transmitter: a serial interface used for debugging and measurement logs.                                                                                             |
| Interrupt     | An event that temporarily redirects firmware execution to handle a time-sensitive task, such as sampling.                                                                                            |
| Signal Loss   | A disconnected ECG input or absence of a valid ECG signal. After 10 seconds, the firmware displays a no-signal message and suppresses the BPM reading and buzzer alert until a valid signal returns. |
| Simulated ECG | A test waveform representing an ECG signal, used to validate sampling, waveform display, and heart-rate calculation at known rates.                                                                  |

**5.2 Functionality**

| ID     | Requirement                                                                                                                                                                                                                                                                                                          | Validation technique                                                                                                                                                                                                                                   |
| ------ | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| SRS-01 | **ECG Sampling:** The ATmega328PB shall sample the analog signal using its internal ADC at a minimum frequency of 125 Hz and a target of 500 Hz.                                                                                                                                                               | Apply a simulated ECG waveform and verify the sampling rate using UART, timer interrupts, or an oscilloscope.                                                                                                                                          |
| SRS-02 | **Real-Time Visualization:** The system shall display a continuously updating ECG waveform on the LCD along with HR or BPM. The LCD waveform shall receive at least 50 plotted-point updates per second for a continuous-looking trace.                                                                        | Apply a simulated ECG waveform and verify that the displayed QRS complex matches the input. Ensure that the LCD runs for a minimum of 3 minutes without freezing or glitching.                                                                         |
| SRS-03 | **Heart Rate Calculation:** The system shall detect the R peaks within the ECG signal and calculate the heart rate in beats per minute. Accuracy should be within 5 BPM of the actual heart rate.                                                                                                              | Provide pulsed signals at 3 different rates and ensure the BPM indicator on the LCD or through UART is within +/- 5 BPM of the actual rate.                                                                                                            |
| SRS-04 | **Buzzer Alert for Abnormal Heart Rate:** The buzzer shall sound at approximately 200 Hz for 1–40 BPM and approximately 400 Hz for 140 BPM and above. It shall remain silent at 0 BPM and from 41 through 139 BPM.                                                                                            | Test 0, 1, 40, 41, 139, and 140 BPM to verify the silent range and both inclusive alert thresholds. Measure both tone frequencies.                                                                                                                     |
| SRS-05 | **UI Control:** Upon pressing the power button, the LCD shall turn on and begin displaying the QRS complex and BPM value, and the LED shall illuminate. Repressing the button should turn off the device. A second button shall toggle the display option between the ECG waveform and heart rate information. | Press the button repeatedly and verify that ECG acquisition starts and stops, the LCD changes modes, and the LED responds correctly. Image of each status: image/README/status_stat.png, image/README/status_qrs.png, image/README/status_dual.png. |
| SRS-06 | **Signal Loss Handling:** If the ECG input is disconnected or no valid signal is detected for 10 seconds, the system shall display a "No Signal" or equivalent message and suppress the BPM reading and buzzer alert until a valid signal returns.                                                             | LO+ and LO- return high when signal is lost, from the eval board. We used a GPIO to return a global variable, status, which controls the LED and status color. image of functionality:                                                                 |
| SRS-07 | **BPM Display:** After detecting a heartbeat, the system shall update the displayed BPM within 15 seconds.                                                                                                                                                                                                     | Apply simulated ECG signals at several known heart rates and measure the time from a rate change to the corresponding display update using a stopwatch or phone.                                                                                       |
| SRS-08 | **Continuous Operation:** The system shall acquire and display ECG data continuously for at least 5 minutes without freezing or requiring a reset of the system.                                                                                                                                               | Run the device with a simulated ECG input for 5 minutes and check for interruptions, display freezes, or unexpected resets. If this passes, run the device for an extended period and record the time of any faults.                                   |

### 6. Hardware Requirements Specification (HRS)

**6.1 Definitions and Abbreviations**

| Term                             | Definition                                                                                                                                      |
| -------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------- |
| HRS                              | Hardware Requirements Specification: defines required electrical and physical characteristics and how they will be validated.                   |
| Single-Lead ECG                  | One ECG measurement channel obtained from the voltage difference between two measurement electrodes, with a third electrode used for body bias. |
| Lead-Off Detection               | Detection of a disconnected measurement electrode.                                                                                              |
| PWM                              | Pulse-width modulation: a digital output waveform used to drive the passive piezoelectric transducer.                                           |
| I²C                             | Inter-Integrated Circuit: a synchronous serial interface using clock and data lines.                                                            |
| SPI                              | Serial Peripheral Interface: a synchronous serial interface used to communicate with peripheral devices such as the display.                    |
| Passive Piezoelectric Transducer | An audible output component driven by an external electrical waveform, allowing firmware to select the alert frequency.                         |
| Momentary Pushbutton             | A switch that returns to its resting state when released and provides user input to the ATmega328PB.                                            |
| Regulated Supply                 | A power supply designed to maintain the required output voltage as battery voltage and circuit load change. The project requires 3.3 V ±5%.    |
| Clipping                         | Distortion that occurs when a signal exceeds the voltage range a circuit or ADC can represent.                                                  |

**6.2 Functionality**

| ID     | Description                                                                                                                                                                                                                                                                                                                              | Validation technique                                                                                                                                                                                                                                                                        |
| ------ | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| HRS-01 | **ECG Signal Acquisition:** The system shall use a three-electrode, single-lead ECG analog front end to acquire cardiac electrical activity and provide an analog output compatible with the ATmega328PB ADC input range. The ECG front end shall also provide lead-off detection to identify disconnected measurement electrodes. | Apply a known test waveform to the ECG front end and verify that its analog output remains within the ADC input range without clipping. Connect and disconnect the measurement electrodes individually and verify that the corresponding lead-off signals are detected by the ATmega328PB.  |
| HRS-02 | **System Power:** The system shall operate from a regulated 3.3 V ±5% supply. All major components, including the ATmega328PB, ECG analog front end, display, and user-interface circuitry, shall be electrically compatible with the 3.3 V power and logic domain.                                                               | Measure the 3.3 V rail with a digital multimeter while the complete system is operating. Verify that the supply voltage remains between 3.135 V and 3.465 V and that all connected subsystems operate normally without resets or communication failures.                                    |
| HRS-03 | **Graphical Display:** The system shall include a graphical display with a resolution of at least 128 × 64 pixels, communicating with the ATmega328PB through I²C or SPI. The display hardware shall support simultaneous visualization of the ECG waveform, BPM value, and electrode connection status.                         | Display a known test waveform, BPM value, and lead status simultaneously. Verify that all elements are clearly visible and that digital communication between the ATmega328PB and display operates correctly using a logic analyser or oscilloscope.                                        |
| HRS-04 | **Audible Alert Output:** The system shall include a passive piezoelectric transducer driven by a PWM-capable output of the ATmega328PB. The transducer shall be capable of producing at least two distinguishable audible tones for different alert conditions while operating from the 3.3 V system.                             | Drive the piezo with two programmed PWM frequencies and verify the output waveform and frequency using an oscilloscope or logic analyzer. Confirm that both tones are clearly audible and distinguishable during normal device operation.                                                   |
| HRS-05 | **User Control Input:** The system shall include a momentary pushbutton connected to a digital input of the ATmega328PB to allow the user to switch between the idle and active measurement. Additionally it will include a button to toggle between the QRS wave and statistics(BPM). states.                                     | Press the pushbutton repeatedly and verify that the ATmega328PB detects each press and correctly transitions between idle and active measurement states without unintended multiple transitions. Verify that pressing the pushbutton updates the LCD screen.                                |
| HRS-06 | **Portable Battery Power:** The system shall operate from a standalone battery-powered source and provide the regulated 3.3 V ±5% supply defined in HRS-02. While ECG electrodes are attached to a user, the device shall not be simultaneously connected to mains-powered equipment or a USB-powered host computer.              | Power the complete system solely from the battery source and operate the ECG acquisition, display, status indicators, and alert circuitry for at least 5 minutes. Verify that the system remains functional without resets and that the regulated supply remains within the required range. |
| HRS-07 | **Status Indicator:** The system shall include at least one LED driven by a digital output of the ATmega328PB to provide a visible indication of the device operating state.                                                                                                                                                       | Command the system between idle and active measurement states using the control button and verify that the LED changes state accordingly. Measure the LED control signal with a multimeter, oscilloscope, or logic analyzer to verify correct electrical operation.                         |

### 7. Bill of Materials (BOM)

https://docs.google.com/spreadsheets/d/1KBFTJuBjLsbWtBLyIm2XzEv-prqk1y54U0NLaHctBtY/edit?usp=sharing

### 8. Final Demo Goals

For our final demonstration, our team will showcase the portable ECG by connecting it to at least two team members using the three surface electrodes on each wrist and the left ankle. With the device operating on a battery pack, we will demonstrate its ability to continuously update the QRS waveform on the LCD while the user is moving. We will first display each team member's resting heart rate while they are sitting or standing in place, and then have them perform some reasonable, light activity to elevate their heart rate. While they are moving, the LCD should show the QRS waveform updating and the BPM indication increasing, then slowly decreasing post-activity. This demonstration will exemplify the device's real-time signal acquisition without confining the person to a specific location.

The demonstration will be completed indoors and will not require any external or specialized equipment. The primary constraints will be ensuring consistent electrode placement across team members and ensuring that the batteries have enough power to keep the device on throughout the demonstration. A backup ECG signal will also be provided in case live measurements are unsuccessful at the time of the demonstration or cannot be performed safely.

### 9. Sprint Planning

Our team will organize the project into multiple sprints, each with specific milestones and measurable deliverables. We will prioritize ECG signal acquisition, ADC sampling, waveform visualization, and preliminary BPM calculation for the MVP demo on November 20, 2026. The following sprint will focus on BPM refinements, display controls, status LEDs, and audible alerts before portable integration. Each sprint will build upon the previous one, allowing us to identify and resolve technical challenges and reevaluate future goals. We will evaluate completed tasks against our software and hardware requirements to ensure we remain on schedule.

| Sprint                                                 | Schedule and milestone                                                                                                                                                                                                                                                                                                                                                           | Planned work                                                                                                                                                                                                                                                                                                                                                        | Deliverable                                                                                                                        |
| ------------------------------------------------------ | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------- |
| Sprint 1: Circuit Development and Initial Integration  | October 26 to November 13. November 6: Finalize bill of materials, component selection, and parts ordering. Begin analog circuit prototyping and develop initial ADC and LCD test programs. November 13 (Sprint Review #1): Demonstrate ECG signal amplification and filtering using a simulated input, verify ADC sampling through UART, and establish basic LCD communication. | Finalize components. Prototype the analog circuit. Develop and test ADC and LCD interfaces.                                                                                                                                                                                                                                                                         | Functional analog acquisition circuit and independently tested MCU/LCD interfaces.                                                 |
| Sprint 2: Signal Processing and MVP Demo               | November 14 to November 20, 2026. November 20 (Sprint Review #2 and MVP Demo): Demonstrate ECG acquisition, ADC sampling, waveform visualization, and preliminary BPM calculation using simulated ECG signals.                                                                                                                                                                   | Integrate the filtered analog ECG signal with the ATmega328PB. Implement continuous ADC sampling and real-time LCD waveform visualization. Develop R-peak detection and preliminary BPM calculation.                                                                                                                                                                | Working MVP with integrated ECG acquisition, ADC sampling, waveform visualization, and preliminary BPM calculation by November 20. |
| Sprint 3: Refinement and Validation                    | November 21 to November 25. November 25: Complete refinements and validate the remaining core software and hardware requirements.                                                                                                                                                                                                                                                | Refine BPM calculation and validate it against simulated ECG signals at known heart rates. Integrate display controls, status LEDs, and buzzer functionality. Resolve remaining hardware/software communication issues.                                                                                                                                             | Refined ECG monitor prototype with validated BPM calculation, display controls, status indicators, and audible alerts.             |
| Sprint 4: Portable Integration and Final Demonstration | November 26 to December 4. December 4 (Final Demo): Demonstrate the portable monitor on two team members, showing an increase in BPM and decreased R-R intervals following physical activity. December 7: Complete final documentation, GitHub updates, and project report.                                                                                                      | Integrate all components with the battery supply and portable enclosure. Validate signal quality, BPM accuracy, battery operation, and user interface functionality. Following instructor-approved electrical safety verification, test ECG acquisition on team members at rest and after light physical activity. Complete final documentation and project report. | Fully integrated portable ECG prototype with documented validation results and updated GitHub project materials.                   |

Responsibilities will be divided among Bryan, Jimmy, and Matt, with individual ownership of analog ECG acquisition, embedded firmware and signal processing, and display and mechanical integration. All three members will collaborate on system integration, testing, and validation.

**This is the end of the Project Proposal section. The remaining sections will be filled out based on the milestone schedule.**

## Sprint Review #1

### Last week's progress

#### Buzzer Updates (SRS-04) (HRS-04)

The buzzer was implemented using Timer2 on the ATMega328PB with PD3 used as the PWM output pin. The buzzer produces approximately 200 Hz and 400 Hz for the low and high alerts, respectively. The original proposal used alerts below 60 BPM and above 100 BPM. We widened the alert-free range to 41–139 BPM so the buzzer would trigger less often, while keeping both tone frequencies.

![1794532425514](image/README/buzzer_200hz.png)

![1794532433351](image/README/buzzer_400hz.png)

code: [Buzzer Code](https://github.com/upenn-embedded/mattjimmybryan/blob/main/buzzer.c)

These oscilliscope images demonstrate that our firmware allows us to run the specified frequencies for bradycardia and tachycardia on our system. 200Hz for bradycardia and 400Hz for tachycardia. This testing demonstrated that the microcontroller can generate two distinguishable frequencies mimicking our HRS-04 specification.

#### LCD Updates (HRS-03)

LCD communication and display functionality were successfully implemented and tested. The display is currently capable of updating different battery conditions, displaying the team name, our operating modes, and an empty section for the live QRS complex that will be generated once our hardware arrives. These tests establish basic communication using SPI to transfer data between the ATMega328PB and the LCD. The real team ECG waveform propogated onto the LCD is still required before full signoff on HRS-03, but as much progress was made with the current hardware constraints.

![alt text](image/README/w-s1.jpg)
demonstration of 80% battery life mapped to the LCD

![alt text](image/README/w-s2.jpg)
demonstration of 45% battery life mapped to the LCD

![alt text](image/README/w-s3.jpg)
demonstration of 6% battery life mapped to the LCD

![alt text](image/README/w-s4.jpg)
demonstration of connection/status indicator functionality (connected)

![alt text](image/README/w-s5.jpg)

code: [LCD File](https://github.com/upenn-embedded/mattjimmybryan/blob/main/lcd.c)
demonstration of connection/status indicator functionality (disconnected)

#### ECG Filter Updates (SRS-01)

code: [ECG Filter File](https://github.com/upenn-embedded/mattjimmybryan/blob/main/ecgfilter.c)

The initial ECG acquisition and ADC processing firmware was developed in preparation for the arrival of our heart rate sensors still pending arrival. The current state of the implementation uses an array of size 250 to hold data points of the tracked heart rate. The samples are collected through the ADC and Timer1 on PC0 with a sampling rate of 500Hz. The stored data in the buffer will later be what gets used to plot our QRS on the LCD.

A preliminary R-R interval estimation was also started, however without the sensors it is not possible to accurately predict thresholds and logic to track until parts arrive. Full signoff of SRS-01 will be completed once the ECG hardware and electrodes are available and the actual rates and ADC thresholds can be tested.

### Current state of project

As of November 13th, 2026 several major subsystems are functioning independently. The buzzer has been implemented, and verified at required frequencies (200Hz and 400Hz). The basic LCD display communication is consistenly functioning from an on/off state, updates on battery and status are functional and the overall display layout is in place for ease of further expansion to live data tracking. Additionally, the ECG firmware is in place for time controlled sampling and data storage. However, this portion of the system has not yet been validated.

The primary remaining challenge wil be integrating the ADC data collection and plotting algorithm, along with adding an additional button to control the mode and LCD information displayed (QRS, health related statistics and information, etc.)

### Next week's plan

As parts start to funnel in we plan on continuously integrating up to our minimally viable product (MVP) demo that we will be demonstrating on the Friday before Thanksgiving. As the remaining hardware and electrodes for our system arrive we will begin to start connecting the independent systems together to ensure functionality works as expected.

We have created the following tasks that we intend to work on moving forward.

Tasks:

1. Integration of ECG analog filtration system with ADC
2. Verify 500 Hz sampling rate
3. Test R-R peak detection
4. Verify BPM calculation
5. Integrate BPM with buzer
6. Add LCD mode control button

## Sprint Review #2

### Last week's progress:

Previously assigned task Checklist:

1. Integration of ECG analog filtration system with ADC (DONE)
2. Verify 500 Hz sampling rate (DONE)
3. Test R-R peak detection (DONE)
4. Verify BPM calculation (PARTIALLY COMPLETE)
5. Integrate BPM with buzer (PARTIALLY COMPLETE)
6. Add LCD mode control button (DONE)

Reasons for incomplete tasks:
4 + 5. The Buzzer was not yet integrated because we are seeing inconsistent readings when directly connecting to a person and reading data, the BPM calculation updates logically with the signal seen on the LCD but is not matching expected BPM and thus we are in the process of determining what the next best way to proceed is. The buzzer would essentially always be on since the noise causes a BPM calculation of over 100 for a majoirty of the runtime.

### Team's Completed Work

Configured the temperature sensor using I2C. Ports PC4 and PC5 were used for I2C communication.

HRS-06 / HRS-02: Configured power supply. LiPO battery supplies buck/boost converter, which outputs 5V. 5V powers Atmega and LCD display. Atmega bucks voltage down to 3.3 V for the ECG eval board. Channel 1 is the voltage going into the eval board, channel 1 is the output voltage of the buck-boost converter, and channel 2 is the voltage coming out of the battery.

![1795130108795](image/README/power_scope.png)

HRS-07: Configured the LED to turn on when the LCD is on and off when the LCD is off.

![1795132300595](image/README/1795132300595.png)

![1795132315810](image/README/1795132315810.png)

SRS-07 / HRS-03 / HRS-05: Configured temperature and BPM display on LCD. It cycles through three modes: QRS, STAT, and DUAL. QRS shows only the waveform, STAT shows only statistics (temp and BPM), and DUAL shows both.

![1795132967364](image/README/status_dual.png)

![1795132981971](image/README/status_qrs.png)

![1795133000224](image/README/status_stat.png)

SRS-01: Configured ADC output operates at 500 Hz. PC1 for timer1 is the output

![1795133677585](image/README/adc_refresh_rate.png)

SRS-02: The earlier implementation measured approximately 76 Hz for waveform updates using the oscilloscope capture shown here.

![1795133869444](image/README/lcd_refresh_rate.png)

HRS-06: Entire system works purely on battery power.

![1795134192116](image/README/1795134192116.png)

### Current state of project

Our Heartware project has almost acheived the MVP state!
The AD8232 ECG outputs are sampled by the ATMega328PB ADC using Timer1 and PC0 at a verified 500Hz. The sampling verification was done using PC1 and the refresh was done using the PC1 pin updating the LCD. The System now supports an ON/OFF control along with a second button that controls 3 different mode displays (QRS, STATS, DUAL). The temperature and BPM are displayed but still need to be verified to confirm that firmware calculations are deriving the correct displayed outputs. The LED status indicator current works with the ON/OFF and will need to be configured further to match when ECG leads are attached to a person or valid signal vs. when they are floating. Remaining work is to refine the R-R detection, and corresponding buzzer activation, implement the lead status, and compact the system into a 3D printed case.

SRS/HRS Checklist:

- SRS-01 --- COMPLETE
- SRS-02 --- COMPLETE
- SRS-03 --- Accurate BPM needs verifcation, but displays
- SRS-04 --- Buzzer Works, pending SRS-03 completion
- SRS-05 --- COMPLETE
- SRS-06 --- NOT IMPLEMENTED
- SRS-07 --- Implemented but not validated
- SRS-08 --- Implemented but not validated
- HRS-01 --- Implemented but not validated
- HRS-03 --- Implemented but not validated
- HRS-04 --- COMPLETE
- HRS-05 --- COMPLETE
- HRS-06 --- COMPLETE
- HRS-07 --- COMPLETE

### Next week's plan

Our next plan will to be to complete the SRS/HRS incompleted tasks and begin designing the 3D printed case to make our device portable. Please refer to the SRS/HRS Checklist to understand where the teams priorities lie moving forward.

## MVP Demo

![1795381943821](image/README/1795381943821.png)

Our new system block diagram: this includes specifications of each IC that we ordered, as well as the new temperature sensor pathway. Our power distribution is also slightly different.

![1795382465979](image/README/1795382465979.png)

Our compacted, one breadboard implementation of the hardware.

![1795382509426](image/README/1795382509426.png)

The first iteration of the lid of the box for our portable ECG monitor: front and back.

![1795382574973](image/README/1795382574973.png)

SRS/HRS Checklist:

- SRS-01 --- COMPLETE
- SRS-02 --- COMPLETE
- SRS-03 --- COMPLETE
- SRS-04 --- COMPLETE
- SRS-05 --- COMPLETE
- SRS-06 --- COMPLETE
- SRS-07 --- COMPLETE
- SRS-08 --- Implemented but not validated
- HRS-01 --- Implemented with simulated heartrate
- HRS-02 --- COMPLETE
- HRS-03 --- COMPLETE
- HRS-04 --- COMPLETE
- HRS-05 --- COMPLETE
- HRS-06 --- COMPLETE
- HRS-07 --- COMPLETE

MVP Demo Slideshow (includes risk management)

[docs.google.com/presentation/d/12h9kgiUYTsj-NEjsOep9HWgDab1scpezJu-YhzjZ2vU/edit?usp=sharing](https://docs.google.com/presentation/d/12h9kgiUYTsj-NEjsOep9HWgDab1scpezJu-YhzjZ2vU/edit?usp=sharing)

## Final Report

### 1. Video

Demo with sim: [drive.google.com/file/d/1J-te_rPl6sFp1eATRA8hN_Gnas1FuXAu/view?usp=sharing](https://drive.google.com/file/d/1J-te_rPl6sFp1eATRA8hN_Gnas1FuXAu/view?usp=sharing)

Demo on Matt: [drive.google.com/file/d/1VHqEyQpgT5AofGDo-OzN_JSiyjP3D4FJ/view?usp=sharing](https://drive.google.com/file/d/1VHqEyQpgT5AofGDo-OzN_JSiyjP3D4FJ/view?usp=sharing)

### 2. Images

Our internal hardware: everything inside the case, front and back.

![1796172520638](image/README/front.png)

![1796172532582](image/README/back.png)

Our housing CAD file:

![1796175262212](image/README/1796175262212.png)

![1796175310067](image/README/1796175310067.png)

The case is 12cm by 11 cm by 5.5cm. 

Our device connected to Matt in STAT mode.

![1796338817264](image/README/1796338817264.png)

Side view, with headphone jack and temperature sensor.

![1796338858150](image/README/1796338858150.png)

Bottom view

![1796338913045](image/README/1796338913045.png)

Top view

![1796338948078](image/README/1796338948078.png)

### 3. Results

#### 3.1 Software Requirements Specification (SRS) Results

| ID     | Description                                                                                                                                                                                                                                                                                                          | Validation Outcome                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               |
| ------ | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| SRS-01 | **ECG Sampling:** The ATmega328PB shall sample the analog signal using its internal ADC at a minimum frequency of 125 Hz and a target of 500 Hz.                                                                                                                                                               | Confirmed. ADC samples at > 500Hz. We pushed it to 2k Hz in order to improve data quality. Oscilloscope image found in readMe: [ADC Refresh Rate](image/README/adc_refresh_rate.png).                                                                                                                                                                                                                                                                                                                                                                                                            |
| SRS-02 | **Real-Time Visualization:** The system shall display a continuously updating ECG waveform on the LCD along with HR or BPM. The LCD waveform shall receive at least 50 plotted-point updates per second for a continuous-looking trace.                                                                        | The earlier firmware targeted approximately 667 waveform updates per second by plotting every third ADC sample at a nominal 2 kHz. The current firmware plots every 27th captured sample, giving approximately 74 Hz at that nominal sampling rate. The earlier oscilloscope capture measured approximately 76 Hz on a prior firmware version. These figures describe how often the firmware updates the waveform. The LCD panel’s physical refresh rate was not measured. The current waveform update rate has not been remeasured. [Earlier scope capture](image/README/lcd_refresh_rate.png). |
| SRS-03 | **Heart Rate Calculation:** The system shall detect the R peaks within the ECG signal and calculate the heart rate in beats per minute. Accuracy should be within 5 BPM of the actual heart rate.                                                                                                              | Confirmed. Further tested to find that BPM calculation is accurate (within 5 BPM) for ranges from 30 BPM - 140 BPM. Image of 80 bpm from the simulator:<br />[BPM](image/README/bpm_accuracy_80.jpg).                                                                                                                                                                                                                                                                                                                                                                                             |
| SRS-04 | **Buzzer Alert for Abnormal Heart Rate:** The buzzer shall sound at approximately 200 Hz for 1–40 BPM and approximately 400 Hz for 140 BPM and above. It shall remain silent at 0 BPM and from 41 through 139 BPM.                                                                                            | Firmware implements the revised thresholds, including alerts at exactly 40 and 140 BPM. The scope images document the two tone frequencies. Scope images: [200hz](image/README/buzzer_200hz.png) and [400hz](image/README/buzzer_400hz.png)                                                                                                                                                                                                                                                                                                                                                    |
| SRS-05 | **UI Control:** Upon pressing the power button, the LCD shall turn on and begin displaying the QRS complex and BPM value, and the LED shall illuminate. Repressing the button should turn off the device. A second button shall toggle the display option between the ECG waveform and heart rate information. | Modified. The original requirement called for the button to turn the device off. The final design uses that button to toggle only the LCD backlight, allowing ECG acquisition to continue while the screen is dark. The mode button cycles through QRS, STAT, and DUAL. [QRS](image/README/status_qrs.png) · [STAT](image/README/status_stat.png) · [DUAL](image/README/status_dual.png).                                                                                                                                                                                                         |
| SRS-06 | **Signal Loss Handling:** If the ECG input is disconnected or no valid signal is detected for 10 seconds, the system shall display a "No Signal" or equivalent message and suppress the BPM reading and buzzer alert until a valid signal returns.                                                             | **Partially confirmed.** The AD8232 lead-off signal reaches the ATmega328PB through GPIO. Disconnecting and reconnecting electrodes demonstrated the LCD and LED connection-status changes. The current firmware continues to update BPM and the buzzer independently of lead status. **Evidence:** [Disconnected Status](image/README/status_disconnected.jpg) and [ECG Lead-Off Demonstration](https://github.com/upenn-embedded/mattjimmybryan/blob/main/Videos/ecg_matt_status.MOV).                                                                                               |
| SRS-07 | **BPM Display:** After detecting a heartbeat, the system shall update the displayed BPM within 15 seconds.                                                                                                                                                                                                     | A nonzero BPM in STAT or DUAL mode requires two detected R peaks. At a steady 80 BPM, the calculated update time is approximately 0.75 seconds after the first detected peak (60 ÷ 80), assuming the next beat is detected. [Startup video](Videos/bpm_startup.MOV).                                                                                                                                                                                                                                                                                                                             |
| SRS-08 | **Continuous Operation:** The system shall acquire and display ECG data continuously for at least 5 minutes without freezing or requiring a reset of the system.                                                                                                                                               | The five-minute simulated ECG test has no documented pass result.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                |

**Battery runtime estimate.** Based on a nominal battery capacity of 1,200 mAh and measured current draw of 70 mA with the backlight on and 50 mA with it off, estimated runtime is approximately 17 hours with the backlight on and 24 hours with it off. These are current-based estimates. A full-discharge runtime was not measured. [Backlight on measurement](image/README/power_backlight_on.JPG) · [Backlight off measurement](image/README/power_backlight_off.JPG)

3.2 Hardware Requirements Specification (HRS) Results

| ID     | Description                                                                                                                                                                                                                                                                                                                              | Validation Outcome                                                                                                                                                                                                                                                                                                                                                                                                                                  |
| ------ | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| HRS-01 | **ECG Signal Acquisition:** The system shall use a three-electrode, single-lead ECG analog front end to acquire cardiac electrical activity and provide an analog output compatible with the ATmega328PB ADC input range. The ECG front end shall also provide lead-off detection to identify disconnected measurement electrodes. | Confirmed. ECG acquires signal from both person / simulator, and status symbol is red whenever either both arm leads or the torso lead is disconnected. Video found in<br />[ECG Matt Video](Videos/ecg_matt_status.MOV).                                                                                                                                                                                                                          |
| HRS-02 | **System Power:** The system shall operate from a regulated 3.3 V ±5% supply. All major components, including the ATmega328PB, ECG analog front end, display, and user-interface circuitry, shall be electrically compatible with the 3.3 V power and logic domain.                                                               | Modified. The original design specified a single regulated 3.3 V supply. In the final design, the LiPo feeds a buck-boost converter that supplies 5 V to the ATmega328PB MCU board and LCD. The MCU board provides a separate 3.3 V supply to the AD8232 ECG front end. The existing oscilloscope capture shows the battery voltage (blue), the 5 V rail (yellow), and the 3.3 V rail (green). [Voltage measurements](image/README/power_scope.png). |
| HRS-03 | **Graphical Display:** The system shall include a graphical display with a resolution of at least 128 × 64 pixels, communicating with the ATmega328PB through I²C or SPI. The display hardware shall support simultaneous visualization of the ECG waveform, BPM value, and electrode connection status.                         | Confirmed. Our UI includes three modes, which in DUAL includes the waveform, bpm value, temperature reading, connection status, and a battery estimate. Image found in [Status](images/README/status_dual.png).                                                                                                                                                                                                                                     |
| HRS-04 | **Audible Alert Output:** The system shall include a passive piezoelectric transducer driven by a PWM-capable output of the ATmega328PB. The transducer shall be capable of producing at least two distinguishable audible tones for different alert conditions while operating from the 3.3 V system.                             | Confirmed. The buzzer produces approximately 200 Hz for 1–40 BPM and approximately 400 Hz for 140 BPM and above, as specified in SRS-04. Video in [Buzzer](Videos/buzzer_check.MOV).                                                                                                                                                                                                                                                               |
| HRS-05 | **User Control Input:** The system shall include a momentary pushbutton connected to a digital input of the ATmega328PB to allow the user to switch between the idle and active measurement. Additionally it will include a button to toggle between the QRS wave and statistics(BPM). states.                                     | Modified. The original pushbutton was intended to switch between idle and active measurement. The implemented backlight button changes LCD illumination only. ECG acquisition continues in either backlight state. A separate button cycles through QRS, STAT, and DUAL. [Button demonstration](Videos/button_check.MOV).                                                                                                                            |
| HRS-06 | **Portable Battery Power:** The system shall operate from a standalone battery-powered source and provide the regulated 3.3 V ±5% supply defined in HRS-02. While ECG electrodes are attached to a user, the device shall not be simultaneously connected to mains-powered equipment or a USB-powered host computer.              | Confirmed. System works through our LiPO battery. Image of power system: image/README/power_scope.png. Image of Matt being hooked up to the ECG for 10minutes: [BPM Fast](image/README/matt_timing.jpg).                                                                                                                                                                                                                                            |
| HRS-07 | **Status Indicator:** The system shall include at least one LED driven by a digital output of the ATmega328PB to provide a visible indication of the device operating state.                                                                                                                                                       | Confirmed. LED status works in conjunction with status connect/disconnect, as shown in [Status](images/README/status_dual.png).                                                                                                                                                                                                                                                                                                                     |

### 4. Conclusion

Throughout this project, our team learned embedded engineering at the systems level. Through our portable ECG, we learned to handle analog signal processing, buttons, LEDs, buzzers, batteries, and power management and to make design decisions for all components from both hardware and software perspectives.

Meeting our design requirements went surprisingly well. Our team was able to both sample and display signals at much higher frequencies than we set out to achieve, and this allowed us to further fine-tune other areas of the project.

We are most proud of the LCD’s simplicity and sophistication, as it is an easy design to follow yet can properly handle a multi-mode ECG display without severe glitching. Additionally, we are proud of the ECG graph display. It required additional RC filtering, software tricks for ADC clamping, and LCD drawing skills we learned in previous labs.

We gained valuable experience in creating drivers for the different peripherals in our design. Organizing the code for ECG signals, the LCD, the buzzer, and the modes gave us practice using the software skills we learned in the course and organizing the software at a systems level, with an overarching FSM in our main C file. Outside of the technical benefits, we gained an understanding of the commitment to working on a difficult project in a group. Being able to hand off responsibilities, meet at obscure times, and meet the expectations of one another is a valuable skill in the realm of engineering.

We changed our approach when it came to handling a person's actual heart rate. We saw early success leveraging the ECG simulator to mimic known heart rates on our LCD. However, it took much more manpower to see a similar degree of success when attaching our device to a real person. Through additional post-filtering between our ECG IC and the ATmega and effective clamping of ADC readings in our firmware, we eventually achieved a real-time signal display that our team feels proud of.

This relates closely to our changes in approach. Our team could have leveraged a 2-stage op-amp design in place of the RC filtering in order to scale the ADC signals received by the ATmega328PB and improve the display. Additionally, due to time constraints, our team would have liked to move to a protoboard design with soldered joints rather than a breadboard design.

Potential next steps:

- improved housing
- more compact design (small buttons, LED, etc.)
- higher degree of sophistication in ADC filtering
- larger screen
- more statistics
- user messages for disconnected design

## References

[TMP117 Datasheet](tmp117(1).pdf)

[2026 Heart and Stroke Statistics Fact Sheet](https://www.heart.org/-/media/PHD-Files-2/Science-News/2/2026-Heart-and-Stroke-Stat-Update/At-A-Glance/2026-Stats-Update-Fact-Sheet-At-A-Glance-Statistics_final.pdf?sc_lang=en&utm_source=chatgpt.com)

[ATmega328PB Datasheet](<ATmega328PB Datasheet.pdf>)

[AD8232 Datasheet](https://www.analog.com/en/products/ad8232.html)

LCD Library (Lab 4: Pong): [LCD_GFX.c](LCD_GFX.c), [LCD_GFX.h](LCD_GFX.h)
