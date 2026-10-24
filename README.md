# Final Project

**Team Number: 31**

**Team Name:**

| Team Member Name | Email Address       |
|------------------|---------------------|
| Bryan Chen         | byxchen@engineering.upenn.edu           |
| Matt Hudson         | mrhudson@engineering.upenn.edu           |
| Jimmy Qiu         | boyuanq2@engineering.upenn.edu           |

**GitHub Repository URL:** https://github.com/upenn-embedded/mattjimmybryan

**GitHub Pages Website URL:** [for final submission]*

## Final Project Proposal

### 1. Abstract

In this project, we aim to develop a portable electrocardiogram(ECG) monitor using the ATmega328PB, peripheral circuitry and an LCD display for user interaction. The ECG signals will be acquired through surface electrodes, amplified using an instrumentation amplifier, and accompanied by signal filtering techniques to extract electrical cardiac activity. The LCD will continuously display the QRS complex while calculating the beats per minute (BPM). Additional features will include battery powered operation, audible alert when abnormal heart rates are detected, and LEDS to indicate device status(on or off). The final design will integrate hardware and software codesign and analog to digital signal conversion to provide real-time visualization of the user’s cardiac health and basic information.

### 2. Motivation
Cardiovascular disease remains a major public health concern, affecting ~131 million Americans in 2026. However, despite its prevalence, cardiac care and treatments impose significant financial boundaries, with procedures for implantable devices such as pacemakers costing between $6,400 - $17,700. The steep cost paired with the large affected demographic make accessible technologies even more necessary in improving awareness and health of the greater population. Our project aims to address these needs by developing a low cost and portable medical device for real time display of a user’s current cardiovascular health. By combining inexpensive electrical components with embedded firmware we can provide access to those who may be concerned about their health with a significantly smaller financial risk. While our device will not be able to replace professional equipment, or clinical care, it represents an opportunity to explore how engineering techniques can create an affordable device to provide basic information and create a larger understanding to the general population. 

Source: [2026 Heart and Stroke Statistics Fact Sheet](https://www.heart.org/-/media/PHD-Files-2/Science-News/2/2026-Heart-and-Stroke-Stat-Update/At-A-Glance/2026-Stats-Update-Fact-Sheet-At-A-Glance-Statistics_final.pdf?sc_lang=en&utm_source=chatgpt.com)

### 3. System Block Diagram

### 4. Design Sketches

### 5. Software Requirements Specification (SRS)

**5.1 Definitions, Abbreviations**

Here, you will define any special terms, acronyms, or abbreviations you plan to use for hardware

**5.2 Functionality**

| ID | Requirement | Validation technique |
| --- | --- | --- |
| SRS-01 | **ECG Sampling:** The ATmega328PB shall sample the analog signal using its internal ADC at a minimum frequency of 125 Hz and a target of 500 Hz. | Apply a simulated ECG waveform and verify the sampling rate using UART, timer interrupts, or an oscilloscope. |
| SRS-02 | **Real-Time Visualization:** The system shall display a continuously updating ECG waveform on the LCD along with HR or BPM. The display refresh rate shall be at least X Hz to appear seamless. | Apply a simulated ECG waveform and verify that the displayed QRS complex matches the input. Ensure that the LCD runs for a minimum of 3 minutes without freezing or glitching. |
| SRS-03 | **Heart Rate Calculation:** The system shall detect the R, Q, and S peaks within the ECG signal and calculate the heart rate in beats per minute. Accuracy should be within 5 BPM of the actual heart rate. | Provide pulsed signals at 3 different rates and ensure the BPM indicator on the LCD or through UART is within +/- 5 BPM of the actual rate. |
| SRS-04 | **Buzzer Alert for Abnormal Heart Rate:** The system shall activate a buzzer while the heart rate is above 100 BPM or below 60 BPM. The output tones will have frequencies separated by a factor of 2. | Hardcode BPM values outside the intended range in the firmware and verify that the frequencies are approximately 200 Hz and 400 Hz, respectively. Then test within the 60–100 BPM range and confirm that no buzzer output is triggered. |
| SRS-05 | **UI Control:** Upon pressing the power button, the LCD shall turn on and begin displaying the QRS complex and BPM value, and the LED shall illuminate. Repressing the button should [requirement incomplete]. | Press the button repeatedly and verify that ECG acquisition starts and stops, the LCD changes modes, and the LED responds correctly. |
| SRS-06 | **Signal Loss Handling:** If the ECG input is disconnected or no valid signal is detected for 10 seconds, the system shall display a “No Signal” or equivalent message and suppress the BPM reading and buzzer alert until a valid signal returns. | Disconnect the electrodes or simulated input; verify the message appears within the required time and that the BPM (and potential buzzer resume) only after the signal returns. |
| SRS-07 | **BPM Display:** After detecting a heartbeat, the system shall update the displayed BPM within 15 seconds. | Apply simulated ECG signals at several known heart rates and measure the time from a rate change to the corresponding display update using a stopwatch or phone. |
| SRS-08 | **Continuous Operation:** The system shall acquire and display ECG data continuously for at least 5 minutes without freezing or requiring a reset of the system. | Run the device with a simulated ECG input for 5 minutes and check for interruptions, display freezes, or unexpected resets. If this passes, run the device for an extended period and record time of any appeared faults. |


### 6. Hardware Requirements Specification (HRS)

**6.1 Definitions, Abbreviations**

Here, you will define any special terms, acronyms, or abbreviations you plan to use for hardware

**6.2 Functionality**

| ID     | Description                                                                                                                        | Validation technique |
| ------ | ---------------------------------------------------------------------------------------------------------------------------------- | --- |
| HRS-01 | A distance sensor shall be used for obstacle detection. The sensor shall detect obstacles at a maximum distance of at least 10 cm. | Place an obstacle 10 cm away and verify that the sensor detects it. |
| HRS-02 | A noisemaker shall be inside the trap with a strength of at least 55 dB.                                                           | Measure the noisemaker output with a sound level meter and verify it reaches at least 55 dB. |
| HRS-03 | An electronic motor shall be used to reset the trap remotely and have a torque of 40 Nm in order to reset the trap mechanism.      | Measure the motor's torque under the conditions required to reset the mechanism and verify it reaches 40 Nm. |
| HRS-04 | A camera sensor shall be used to capture images of the trap interior. The resolution shall be at least 480p.                       | Capture an image and verify its resolution is at least 480p. |
| HRS-05 | [Requirement placeholder.]                                                                                                         | [Validation technique placeholder.] |
| HRS-06 | [Requirement placeholder.]                                                                                                         | [Validation technique placeholder.] |
| HRS-07 | [Requirement placeholder.]                                                                                                         | [Validation technique placeholder.] |
| HRS-08 | [Requirement placeholder.]                                                                                                         | [Validation technique placeholder.] |

### 7. Bill of Materials (BOM)


### 8. Final Demo Goals
For our final demonstration, our team will showcase the portable ECG by connecting it to at least two team members using the three surface electrodes on each wrist and the left ankle. With the device operating on a battery pack, we will demonstrate its ability to continuously update the QRS waveform on the LCD while the user is moving. We will first display each team member's resting heart rate while they are sitting or standing in place, and then have them perform some reasonable, light activity to elevate their heart rate. While they are moving, the LCD should show the QRS waveform updating and the BPM indication increasing, then slowly decreasing post-activity. This demonstration will exemplify the device's real-time signal acquisition without confining the person to a specific location.

The demonstration will be completed indoors and will not require any external or specialized equipment. The primary constraints will be ensuring consistent electrode placement across team members and ensuring that the batteries have enough power to keep the device on throughout the demonstration. A backup ECG signal will also be provided in case live measurements are unsuccessful at the time of the demonstration or cannot be performed safely.

### 9. Sprint Planning

Our team will organize the project into multiple sprints, each with specific milestones and measurable deliverables. We will prioritize the core functionality of ECG signal acquisition, ADC sampling, and LCD visualization before moving on to more advanced features such as the BPM calculation, audible alerts, and the portability of our system . Each sprint will build upon the previous one, allowing us to identify and resolve technical challenges and reevalute future goals. We will evaluate completed tasks against our software and hardware requirements to ensure we remain on schedule.

| Sprint | Schedule and milestone | Planned work | Deliverable |
| --- | --- | --- | --- |
| Sprint 1: Circuit Development and Initial Integration | October 26–November 13<br>November 6: Finalize bill of materials, component selection, and parts ordering; begin analog circuit prototyping and develop initial ADC and LCD test programs.<br>November 13 (Sprint Review #1): Demonstrate ECG signal amplification and filtering using a simulated input, verify ADC sampling through UART, and establish basic LCD communication. | Finalize components; prototype the analog circuit; develop and test ADC and LCD interfaces. | Functional analog acquisition circuit and independently tested MCU/LCD interfaces. |
| Sprint 2: Signal Processing and Display | November 14–November 20<br>November 20 (Sprint Review #2): Demonstrate a moving ECG waveform and preliminary BPM calculation using simulated ECG signals. | Integrate the filtered analog ECG signal with the ATmega328PB; implement continuous ADC sampling and real-time LCD waveform visualization; develop R-peak detection and BPM calculation algorithms. | Integrated ECG acquisition, visualization, and heart-rate processing. |
| Sprint 3: Minimum Viable Product | November 21–November 25<br>November 25 (MVP Demo): Demonstrate the complete ECG signal path from simulated input through amplification, filtering, ADC sampling, BPM calculation, and LCD visualization. | Finalize BPM calculation and validate it against simulated ECG signals at known heart rates; integrate display controls, status LEDs, and buzzer functionality; resolve remaining hardware/software communication issues. | Functional ECG monitor prototype demonstrating all core software and hardware requirements. |
| Sprint 4: Portable Integration and Final Demonstration | November 26–December 4<br>December 4 (Final Demo): Demonstrate the portable monitor on two team members, showing an increase in BPM and decreased R–R intervals following physical activity.<br>December 7: Complete final documentation, GitHub updates, and project report. | Integrate all components with the battery supply and portable enclosure; validate signal quality, BPM accuracy, battery operation, and user interface functionality; following instructor-approved electrical safety verification, test ECG acquisition on team members at rest and after light physical activity; complete final documentation and project report. | Fully integrated portable ECG prototype with documented validation results and updated GitHub project materials. |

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
