# Final Project

**Team Number: 31**

**Team Name:**

| Team Member Name | Email Address                  |
| ---------------- | ------------------------------ |
| Bryan Chen       | byxchen@engineering.upenn.edu  |
| Matt Hudson      | mrhudson@engineering.upenn.edu |
| Jimmy Qiu        | boyuanq2@engineering.upenn.edu |

**GitHub Repository URL:** https://github.com/upenn-embedded/mattjimmybryan

**GitHub Pages Website URL:** [for final submission]*

## Final Project Proposal

### 1. Abstract

In this project, we aim to develop a portable electrocardiogram(ECG) monitor using the ATmega328PB, peripheral circuitry and an LCD display for user interaction. The ECG signals will be acquired through surface electrodes, amplified using an instrumentation amplifier, and accompanied by signal filtering techniques to extract electrical cardiac activity. The LCD will continuously display the QRS complex while calculating the beats per minute (BPM). Additional features will include battery powered operation, audible alert when abnormal heart rates are detected, and LEDS to indicate device status(on or off). The final design will integrate hardware and software codesign and analog to digital signal conversion to provide real-time visualization of the user’s cardiac health and basic information.

### 2. Motivation

Cardiovascular disease remains a major public health concern, affecting ~131 million Americans in 2026. However, despite its prevalence, cardiac care and treatments impose significant financial boundaries, with procedures for implantable devices such as pacemakers costing between $6,400 - $17,700. The steep cost paired with the large affected demographic make accessible technologies even more necessary in improving awareness and health of the greater population. Our project aims to address these needs by developing a low cost and portable medical device for real time display of a user’s current cardiovascular health. By combining inexpensive electrical components with embedded firmware we can provide access to those who may be concerned about their health with a significantly smaller financial risk. While our device will not be able to replace professional equipment, or clinical care, it represents an opportunity to explore how engineering techniques can create an affordable device to provide basic information and create a larger understanding to the general population.

Source: [2026 Heart and Stroke Statistics Fact Sheet](https://www.heart.org/-/media/PHD-Files-2/Science-News/2/2026-Heart-and-Stroke-Stat-Update/At-A-Glance/2026-Stats-Update-Fact-Sheet-At-A-Glance-Statistics_final.pdf?sc_lang=en&utm_source=chatgpt.com)

### 3. System Block Diagram

![1792942552693](image/README/1792942552693.png)

### 4. Design Sketches


![1792942565653](image/README/1792942565653.png)

![ESE 5190 project sketch](ESE5190Sketch.png)

### 5. Software Requirements Specification (SRS)

**5.1 Definitions and Abbreviations**

| Term | Definition |
| ---- | ---------- |
| SRS | Software Requirements Specification; defines required firmware behavior and how it will be validated. |
| Firmware | Software running on the ATmega328PB that controls ECG sampling, signal processing, the display, and user interaction. |
| MCU | Microcontroller unit; the ATmega328PB used to execute the firmware. |
| ADC | Analog-to-digital converter; the MCU peripheral that converts the conditioned ECG voltage into digital samples. |
| ECG | Electrocardiogram; a recording of the heart's electrical activity. |
| HR | Heart rate; the number of heartbeats per minute. |
| BPM | Beats per minute; the unit used to report heart rate. |
| QRS Complex | The portion of an ECG waveform associated with ventricular depolarization. |
| R Peak | A prominent peak within the QRS complex used to identify a heartbeat. |
| R–R Interval | The time between successive detected R peaks; heart rate in BPM equals 60 divided by this interval in seconds. |
| Hz | Hertz; one cycle or event per second, used to express sampling rates, display refresh rates, and buzzer frequencies. |
| Sampling Rate | The number of analog signal measurements acquired per second, expressed in hertz (Hz). |
| Refresh Rate | The number of display updates per second, expressed in hertz (Hz). |
| LCD | Liquid crystal display; the screen used to show the ECG waveform, BPM, and device messages. |
| LED | Light-emitting diode; the indicator used to show device status. |
| UI | User interface; the buttons, display, and indicators used to interact with the device. |
| UART | Universal Asynchronous Receiver/Transmitter; a serial interface used for debugging and measurement logs. |
| Interrupt | An event that temporarily redirects firmware execution to handle a time-sensitive task, such as sampling. |
| Debouncing | Filtering repeated transitions from a mechanical button so one press registers as one action. |
| Signal Loss | A disconnected ECG input or absence of a valid ECG signal; after 10 seconds, the firmware displays a no-signal message and suppresses the BPM reading and buzzer alert until a valid signal returns. |
| Simulated ECG | A test waveform representing an ECG signal, used to validate sampling, waveform display, and heart-rate calculation at known rates. |

**5.2 Functionality**

| ID     | Requirement                                                                                                                                                                                                                                                | Validation technique                                                                                                                                                                                                                     |
| ------ | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| SRS-01 | **ECG Sampling:** The ATmega328PB shall sample the analog signal using its internal ADC at a minimum frequency of 125 Hz and a target of 500 Hz.                                                                                                     | Apply a simulated ECG waveform and verify the sampling rate using UART, timer interrupts, or an oscilloscope.                                                                                                                            |
| SRS-02 | **Real-Time Visualization:** The system shall display a continuously updating ECG waveform on the LCD along with HR or BPM. The display refresh rate shall be at least X Hz to appear seamless.                                                      | Apply a simulated ECG waveform and verify that the displayed QRS complex matches the input. Ensure that the LCD runs for a minimum of 3 minutes without freezing or glitching.                                                           |
| SRS-03 | **Heart Rate Calculation:** The system shall detect the R, Q, and S peaks within the ECG signal and calculate the heart rate in beats per minute. Accuracy should be within 5 BPM of the actual heart rate.                                          | Provide pulsed signals at 3 different rates and ensure the BPM indicator on the LCD or through UART is within +/- 5 BPM of the actual rate.                                                                                              |
| SRS-04 | **Buzzer Alert for Abnormal Heart Rate:** The system shall activate a buzzer while the heart rate is above 100 BPM or below 60 BPM. The output tones will have frequencies separated by a factor of 2.                                               | Hardcode BPM values outside the intended range in the firmware and verify that the frequencies are approximately 200 Hz and 400 Hz, respectively. Then test within the 60–100 BPM range and confirm that no buzzer output is triggered. |
| SRS-05 | **UI Control:** Upon pressing the power button, the LCD shall turn on and begin displaying the QRS complex and BPM value, and the LED shall illuminate. Repressing the button should [requirement incomplete].                                       | Press the button repeatedly and verify that ECG acquisition starts and stops, the LCD changes modes, and the LED responds correctly.                                                                                                     |
| SRS-06 | **Signal Loss Handling:** If the ECG input is disconnected or no valid signal is detected for 10 seconds, the system shall display a “No Signal” or equivalent message and suppress the BPM reading and buzzer alert until a valid signal returns. | Disconnect the electrodes or simulated input; verify the message appears within the required time and that the BPM (and potential buzzer resume) only after the signal returns.                                                          |
| SRS-07 | **BPM Display:** After detecting a heartbeat, the system shall update the displayed BPM within 15 seconds.                                                                                                                                           | Apply simulated ECG signals at several known heart rates and measure the time from a rate change to the corresponding display update using a stopwatch or phone.                                                                         |
| SRS-08 | **Continuous Operation:** The system shall acquire and display ECG data continuously for at least 5 minutes without freezing or requiring a reset of the system.                                                                                     | Run the device with a simulated ECG input for 5 minutes and check for interruptions, display freezes, or unexpected resets. If this passes, run the device for an extended period and record time of any appeared faults.                |

### 6. Hardware Requirements Specification (HRS)

**6.1 Definitions and Abbreviations**

| Term | Definition |
| ---- | ---------- |
| HRS | Hardware Requirements Specification; defines required electrical and physical characteristics and how they will be validated. |
| MCU | Microcontroller unit; the ATmega328PB that controls acquisition, processing, and device outputs. |
| ADC | Analog-to-digital converter; converts the conditioned ECG voltage into digital samples. |
| AFE | Analog front end; circuitry that amplifies and filters the electrode signals before ADC sampling. |
| AD8232 | The ECG analog front-end IC used by the selected sensor module. |
| Single-Lead ECG | One ECG measurement channel obtained from the voltage difference between two measurement electrodes, with a third electrode used for body bias. |
| Lead-Off Detection | Detection of a disconnected measurement electrode. |
| GPIO | General-purpose input/output; MCU pins used for buttons, indicators, and status signals. |
| PWM | Pulse-width modulation; a digital output waveform used to drive the passive piezoelectric transducer. |
| I²C | Inter-Integrated Circuit; a synchronous serial interface using clock and data lines. |
| SPI | Serial Peripheral Interface; a synchronous serial interface used to communicate with peripheral devices such as the display. |
| LCD | Liquid crystal display; a display technology used to present waveforms, numerical values, and device messages. |
| OLED | Organic light-emitting diode; the display technology used by the SSD1306 display candidate. |
| TFT | Thin-film transistor; the technology used to control pixels in the ST7735R LCD display candidate. |
| LED | Light-emitting diode; a status indicator controlled by an MCU digital output. |
| Passive Piezoelectric Transducer | An audible output component driven by an external electrical waveform, allowing firmware to select the alert frequency. |
| Momentary Pushbutton | A switch that returns to its resting state when released and provides user input to the MCU. |
| Regulated Supply | A power supply designed to maintain the required output voltage as battery voltage and circuit load change; the project requires 3.3 V ±5%. |
| Clipping | Distortion that occurs when a signal exceeds the voltage range a circuit or ADC can represent. |
| LDO | Low-dropout linear voltage regulator; provides the regulated 3.3 V system supply. |
| NiMH | Nickel-metal hydride; the rechargeable AA battery chemistry selected for the device. |
| GND | Ground; the common electrical reference for the circuit. |

**6.2 Functionality**

| ID     | Description                                                                                                                                                                                                                                                                                                                              | Validation technique                                                                                                                                                                                                                                                                        |
| ------ | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| HRS-01 | **ECG Signal Acquisition**: The system shall use a three-electrode, single-lead ECG analog front end to acquire cardiac electrical activity and provide an analog output compatible with the ATmega328PB ADC input range. The ECG front end shall also provide lead-off detection to identify disconnected measurement electrodes. | Apply a known test waveform to the ECG front end and verify that its analog output remains within the ADC input range without clipping. Connect and disconnect the measurement electrodes individually and verify that the corresponding lead-off signals are detected by the ATmega328PB.  |
| HRS-02 | **System Power**: The system shall operate from a regulated 3.3 V ±5% supply. All major components, including the ATmega328PB, ECG analog front end, display, and user-interface circuitry, shall be electrically compatible with the 3.3 V power and logic domain.                                                               | Measure the 3.3 V rail with a digital multimeter while the complete system is operating. Verify that the supply voltage remains between 3.135 V and 3.465 V and that all connected subsystems operate normally without resets or communication failures.                                    |
| HRS-03 | **Graphical Display**: The system shall include a graphical display with a resolution of at least 128 × 64 pixels, communicating with the ATmega328PB through I²C or SPI. The display hardware shall support simultaneous visualization of the ECG waveform, BPM value, and electrode connection status.                         | MDisplay a known test waveform, BPM value, and lead status simultaneously. Verify that all elements are clearly visible and that digital communication between the ATmega328PB and display operates correctly using a logic analyser or oscilloscope.                                       |
| HRS-04 | **Audible Alert Output**: The system shall include a passive piezoelectric transducer driven by a PWM-capable output of the ATmega328PB. The transducer shall be capable of producing at least two distinguishable audible tones for different alert conditions while operating from the 3.3 V system.                             | Drive the piezo with two programmed PWM frequencies and verify the output waveform and frequency using an oscilloscope or logic analyzer. Confirm that both tones are clearly audible and distinguishable during normal device operation.                                                   |
| HRS-05 | **User Control Input**: The system shall include a momentary pushbutton connected to a digital input of the ATmega328PB to allow the user to switch between the idle and active measurement states.                                                                                                                                | Press the pushbutton repeatedly and verify that the ATmega328PB detects each press and correctly transitions between idle and active measurement states without unintended multiple transitions.                                                                                            |
| HRS-06 | **Portable Battery Power**: The system shall operate from a standalone battery-powered source and provide the regulated 3.3 V ±5% supply defined in HRS-02. While ECG electrodes are attached to a user, the device shall not be simultaneously connected to mains-powered equipment or a USB-powered host computer.              | Power the complete system solely from the battery source and operate the ECG acquisition, display, status indicators, and alert circuitry for at least 5 minutes. Verify that the system remains functional without resets and that the regulated supply remains within the required range. |
| HRS-07 | **Status Indicator**: The system shall include at least one LED driven by a digital output of the ATmega328PB to provide a visible indication of the device operating state.                                                                                                                                                       | Command the system between idle and active measurement states using the control button and verify that the LED changes state accordingly. Measure the LED control signal with a multimeter, oscilloscope, or logic analyzer to verify correct electrical operation.                         |

### 7. Bill of Materials (BOM)

| Component                        | Part / Candidate                                           |      Qty. | Purpose                                                                                     | Status / Notes                       |
| -------------------------------- | ---------------------------------------------------------- | --------: | ------------------------------------------------------------------------------------------- | ------------------------------------ |
| Microcontroller                  | ATmega328PB course development board                       |         1 | Main microcontroller for ADC sampling, signal processing, display control, and system logic | Lab/course hardware                  |
| ECG Analog Front End             | SparkFun AD8232 Single Lead Heart Rate Monitor (SEN-12650) |         1 | Amplifies and filters the ECG signal, provides analog output and lead-off detection         | Selected                             |
| ECG Lead Cable                   | SparkFun 3-lead ECG electrode cable (CAB-12970)            |         1 | Connects the three surface electrodes to the AD8232 board                                   | Selected                             |
| ECG Electrodes                   | Disposable snap-style ECG electrodes                       |    1 pack | Provides electrical contact with the user for ECG acquisition                               | At least 10–20 electrodes preferred |
| Graphical Display — Candidate A | 128×64 monochrome SSD1306 OLED                            |         1 | Displays the ECG waveform, BPM, and electrode status                                        | OLED candidate; I2C or SPI           |
| Graphical Display — Candidate B | 1.8" 128×160 ST7735R TFT                                  |         1 | Displays the ECG waveform, BPM, and electrode status                                        | TFT candidate; SPI                   |
| Audible Alert                    | PS1240 passive piezoelectric transducer or equivalent      |         1 | Produces firmware-controlled audible alerts for abnormal heart-rate conditions              | Selected                             |
| User Control                     | Momentary pushbutton                                       |         1 | Switches between idle and active measurement states                                         | Reuse Lab 2 component                |
| Status Indicator                 | Indicator LED                                              |         1 | Indicates active measurement/device status                                                  | Reuse Lab 2 component                |
| LED Current-Limiting Resistor    | 330 Ω resistor                                            |         1 | Limits current through the status LED                                                       | Lab stock                            |
| Battery Cells                    | Rechargeable AA NiMH cells                                 |         4 | Portable standalone power source                                                            | Selected                             |
| Battery Holder                   | 4×AA battery holder                                       |         1 | Holds four NiMH cells in series                                                             | Selected                             |
| Voltage Regulator                | MCP1702-3302E/TO 3.3 V LDO                                 |         1 | Regulates the battery-pack voltage to the system 3.3 V rail                                 | Selected                             |
| LDO Input Capacitor              | 1 µF ceramic capacitor                                    |         1 | Stabilizes the input of the MCP1702                                                         | Required for regulator circuit       |
| LDO Output Capacitor             | 1 µF ceramic capacitor                                    |         1 | Provides output stability for the MCP1702                                                   | Required for regulator circuit       |
| Main Power Switch                | SPST slide or toggle switch                                |         1 | Physically disconnects the battery pack from the system                                     | Selected                             |
| Headers / Jumper Wires           | 0.1" headers and jumper wires                              | As needed | Connects the MCU, AD8232, display, and supporting circuitry                                 | Lab stock preferred                  |
| Prototype Board                  | Breadboard and/or protoboard                               | As needed | Supports circuit prototyping and final electrical integration                               | Lab stock preferred                  |
| Enclosure                        | 3D-printed enclosure                                       |         1 | Houses the completed portable ECG prototype                                                 | Final mechanical integration         |

### 8. Final Demo Goals

For our final demonstration, our team will showcase the portable ECG by connecting it to at least two team members using the three surface electrodes on each wrist and the left ankle. With the device operating on a battery pack, we will demonstrate its ability to continuously update the QRS waveform on the LCD while the user is moving. We will first display each team member's resting heart rate while they are sitting or standing in place, and then have them perform some reasonable, light activity to elevate their heart rate. While they are moving, the LCD should show the QRS waveform updating and the BPM indication increasing, then slowly decreasing post-activity. This demonstration will exemplify the device's real-time signal acquisition without confining the person to a specific location.

The demonstration will be completed indoors and will not require any external or specialized equipment. The primary constraints will be ensuring consistent electrode placement across team members and ensuring that the batteries have enough power to keep the device on throughout the demonstration. A backup ECG signal will also be provided in case live measurements are unsuccessful at the time of the demonstration or cannot be performed safely.

### 9. Sprint Planning

Our team will organize the project into multiple sprints, each with specific milestones and measurable deliverables. We will prioritize the core functionality of ECG signal acquisition, ADC sampling, and LCD visualization before moving on to more advanced features such as the BPM calculation, audible alerts, and the portability of our system . Each sprint will build upon the previous one, allowing us to identify and resolve technical challenges and reevalute future goals. We will evaluate completed tasks against our software and hardware requirements to ensure we remain on schedule.

| Sprint                                                 | Schedule and milestone                                                                                                                                                                                                                                                                                                                                                      | Planned work                                                                                                                                                                                                                                                                                                                                                        | Deliverable                                                                                                      |
| ------------------------------------------------------ | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------- |
| Sprint 1: Circuit Development and Initial Integration  | October 26–November 13November 6: Finalize bill of materials, component selection, and parts ordering; begin analog circuit prototyping and develop initial ADC and LCD test programs.November 13 (Sprint Review #1): Demonstrate ECG signal amplification and filtering using a simulated input, verify ADC sampling through UART, and establish basic LCD communication. | Finalize components; prototype the analog circuit; develop and test ADC and LCD interfaces.                                                                                                                                                                                                                                                                         | Functional analog acquisition circuit and independently tested MCU/LCD interfaces.                               |
| Sprint 2: Signal Processing and Display                | November 14–November 20November 20 (Sprint Review #2): Demonstrate a moving ECG waveform and preliminary BPM calculation using simulated ECG signals.                                                                                                                                                                                                                      | Integrate the filtered analog ECG signal with the ATmega328PB; implement continuous ADC sampling and real-time LCD waveform visualization; develop R-peak detection and BPM calculation algorithms.                                                                                                                                                                 | Integrated ECG acquisition, visualization, and heart-rate processing.                                            |
| Sprint 3: Minimum Viable Product                       | November 21–November 25November 25 (MVP Demo): Demonstrate the complete ECG signal path from simulated input through amplification, filtering, ADC sampling, BPM calculation, and LCD visualization.                                                                                                                                                                       | Finalize BPM calculation and validate it against simulated ECG signals at known heart rates; integrate display controls, status LEDs, and buzzer functionality; resolve remaining hardware/software communication issues.                                                                                                                                           | Functional ECG monitor prototype demonstrating all core software and hardware requirements.                      |
| Sprint 4: Portable Integration and Final Demonstration | November 26–December 4December 4 (Final Demo): Demonstrate the portable monitor on two team members, showing an increase in BPM and decreased R–R intervals following physical activity.December 7: Complete final documentation, GitHub updates, and project report.                                                                                                     | Integrate all components with the battery supply and portable enclosure; validate signal quality, BPM accuracy, battery operation, and user interface functionality; following instructor-approved electrical safety verification, test ECG acquisition on team members at rest and after light physical activity; complete final documentation and project report. | Fully integrated portable ECG prototype with documented validation results and updated GitHub project materials. |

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
