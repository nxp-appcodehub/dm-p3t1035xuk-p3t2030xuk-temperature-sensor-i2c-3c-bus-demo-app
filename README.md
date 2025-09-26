# NXP Application Code Hub
[<img src="https://mcuxpresso.nxp.com/static/icon/nxp-logo-color.svg" width="100"/>](https://www.nxp.com)


## P3T1035xUK - P3T2030xUK - I3C, I2C-bus, 0.5 °C accuracy, digital temperature sensor
The [P3T1035xUK](https://www.nxp.com/products/P3T1035xUK) or 
[P3T2030xUK](https://www.nxp.com/products/P3T2030xUK) is a temperature-to-digital converter from -40 °C to +125 °C range. It uses an
on-chip band gap temperature sensor and A-to-D conversion technique with an overtemperature detection.

### P3T1035xUK / P3T2030xUK Functional Block Diagram

  [<img src="./images/PCA9846_Functional_Block_Diagram.png" width="400"/>](PCA9846_Functional_Block_Diagram.png)

### Features
    - I3C and I2C interface
    - Supply range: 1.4 V to 1.98 V
    - Eight different device addresses (A through H) are available
    - Programmable undertemperature and overtemperature registers
    - Resolution: 12 bits (0.0625 °C); supports 8-bit reading
    - Low quiescent current: 6 μA supply current (typical).
    - Package: wafer level chip-scale package, 4 terminals
    - 0.4 mm pitch, 0.91 mm x 0.855 mm x 0.455 mm body
    - Applications : Portable devices, IoT, SSD, Industrial controllers, Servers, PC/notebook

  
### Typical Application Example
 [<img src="./images/PCA9846_typical_application.png" width="500"/>](PCA9846_typical_application.png)

#### Boards : FRDM-MCXN947, FRDM-MCXA153
#### Categories : Temperature Sensor
#### Peripherals : I2C, I3C
#### Toolchains : MCUXpresso IDE
### Table of Contents
1. [Software](#step1)
2. [Hardware](#step2)
3. [Setup](#step3)
4. [Demo Application](#step4)
5. [Know Limitations](#step5)
6. [Support](#step6)
7. [Release Notes](#step7)

## 1. Software<a name="step1"></a>
- [IoT Sensing SDK (ISSDK) v1.8](https://nxp.com/iot-sensing-sdk) offered as middleware in MCUXpresso SDK for supported platforms
- [MCUXpresso IDE v24.12.148](https://www.nxp.com/design/design-center/software/development-software/mcuxpresso-software-and-tools-/mcuxpresso-integrated-development-environment-ide:MCUXpresso-IDE)

## 2. Hardware<a name="step2"></a>
- Target device/s : [P3T1035XUK-ARD](https://www.nxp.com/design/design-center/development-boards-and-designs/P3T1035XUK-ARD) or [P3T2030XUK-ARD](https://www.nxp.com/design/design-center/development-boards-and-designs/P3T2030XUK-ARD)

- Controller board/s : [FRDM-MCXN947](https://www.nxp.com/docs/en/quick-reference-guide/FRDM-MCXN947-QSG.pdf) or 
[FRDM-MCXA153](https://www.nxp.com/document/guide/getting-started-with-frdm-mcxa153:GS-FRDM-MCXAXX)

- Personal Computer and  C USB cable


### 2.1  Controller board and target board set up

    Supported combinations for demo application

    P3T1035XUK-ARD → FRDM-MCXA153

    P3T1035XUK-ARD → FRDM-MCXN947

    P3T2030XUK-ARD → FRDM-MCXA153

    P3T2030XUK-ARD → FRDM-MCXN947
[<img src="./images/hardware-setup_diagram.png" width="600"/>](hardware-setup.png)
    
    Note: All listed target and controller board combinations are electrically and mechanically compatible with this demo application. Ensure proper alignment and secure mounting when pairing the boards.





Example :

[<img src="./images/hardware-setup.png" width="550"/>](hardware-setup.png)


### 2.2 Hardware Reworks 

#### 2.2.1 MCU FRDM-MCXA153

    - No reworks to be done for this base board

#### 2.2.1 MCU FRDM-MCXN947

    Soldering Done at SJ14 and Sj15 like below

[<img src="./images/i3c_init_mcxn947_solder_rework.png" width="550"/>](i3c_init_mcxn947_solder_rework.png)


SJ14 :

[<img src="./images/sj14_i2c.png" width="300"/>](sj14_i2c.png) 


SJ15 :

[<img src="./images/sj15_i2c.png" width="300"/>](sj15_i2c.png) 





## 3. PC Setup<a name="step3"></a>
### 3.1 Step 1: Download and Install required Software(s)
- Install MCUXpresso IDE 24.12.148
- Download and Install [MCUXpresso SDK v24.12.00 for FRDM-MCXN947](https://mcuxpresso.nxp.com/en/builder?hw=FRDM-MCXN947). Make sure to select ISSDK  middleware while building SDK.
- Download and Install [MCUXpresso SDK v24.12.00 for FRDM-MCXA153](https://mcuxpresso.nxp.com/en/builder?hw=FRDM-MCXA153). Make sure to select ISSDK  middleware while building SDK.
- Install Git v2.39.0 (for cloning and running west commands).
- Install Putty/Teraterm for UART.

### 3.2 Step 2: Clone the APP-CODE-HUB/dm-p3t1035xUK/p3t2030xUK-application
    - Clone this repository to get the example projects:
    - Change directory to cloned project folder:<br>
        cd *dm-p3t1035xuk-p3t2030xuk-temperature-sensor-i2c-3c-bus-demo-app*
    
    - Note: If you are using Windows to clone the project, then please configure filename length limit using below command

**git config --system core.longpaths true**

### 3.3 Step 3: Build projects
    - Launch MCUXpresso IDE and select a directory to create your workspace.
    - Install the MCUXpresso v24.12.00 for both FRDM-MCX947 and FRDM-MCXA153:
    - Drag and drop the SDK .zip files into the "Installed SDKs" view within the IDE.
    - In the Quickstart Panel, click "Import Project(s) from File System".
    - Choose "Project directory (unpacked)" and browse to the folder where the project was cloned.
    - Right-click the project in the Project Explorer and select "Build" to compile it.
    - Note : By default, the I2C or I3C controller operates in interrupt mode. 
    - To switch to EDMA mode, modify the following macros in board/RTE_Device.h:
        - Set RTE_I2C0_DMA_EN = 1 for I2C






### 3.4 COMM Setup PC
    After connecting the USB cable between the Host PC and the Target Board, the user should check the assigned COM port using Device Manager.

  [<img src="./images/device_manager.PNG" width="400"/>](device_manager.png)

    Launch the PuTTY or Tera Term application installed on your Windows PC, set the baud rate to 115200, and select the COM port specified in the previous step.

  [<img src="./images/Putty_Serial_Terminal.PNG" width="400"/>](Putty_Serial_Terminal.png)

    After right-clicking the project and selecting 'Debug As', the demo application will launch in interactive mode. Once running successfully, you will see log messages printed in the terminal.

    And for Tera Term, change the font to Use a Font That Supports the Symbol °
    Go to Setup > Font...
    Choose a font like Courier New, Lucida Console, or Consolas



## 4. Demo Application <a name="step4"></a>

    This demo application features a command-line interface ( CLI ) as well as a Graphical user Interface (GUI) that allows users to configure various register settings of the temperature sensor.
[Graphical User Interface (GUI)](#graphical-user-interface)<br>


### 4.1 CLI (Command Line Interface) 

Main Page : 

[<img src="./images/page0.png" width="650"/>](page0.png)



#### 4.1.1 View sensor’s device settings.

    Steps to be followed :

    a. Press '1' to view the current register settings of the sensor.

    Result : 

[<img src="./images/page2.png" width="800"/>](page2.png)


#### 4.1.2 Change/Switch Sensor COMM.

    Steps to be followed :

    a. Press '9' 

[<img src="./images/page99.png" width="600"/>](page2.png)


#### 4.1.3 Reset the sensor to default power-up values (only in I2C Mode)

    Steps to Follow:

    a. Press '0' in the Command-Line Interface (CLI) to reset the sensor to its default power-up values.
    b. Press '1' to verify whether the sensor has been successfully reset by checking sensor's device settings.

    Result :

[<img src="./images/page1.png" width="800"/>](page1.png)




#### 4.1.4 Modify sensor's operating mode

    Steps to be followed :

    a. Press 2
    
    b. Press 1, 2, or 3

    Result : The operating mode get changed .

[<img src="./images/page12.png" width="800"/>](page12.png)

#### 4.1.5 Configure the sensor to operate in latch mode

    Steps to be followed :

    a. Press 3
    
    b. Press 2

    Result : sensor event programmed for latch mode

[<img src="./images/page13.png" width="550"/>](page12.png)

#### 4.1.6 Check whether t_LOW Flag is set under room temperature when t LOW threshold = 35°C

    a. Press 0 to reset the sensor to its default power-up register state.

    b. Press 4 to open the Under-Temperature Configuration menu.

    c. When prompted to modify the settings, select "Yes".

    d. Enter t_LOW = 35, then press ENTER.

    e. Wait for 3 seconds to allow the new threshold to take effect.

    f. Press ENTER again.

    Result : The Under-Temperature Flag will be set if the room temperature below 35°C.

[<img src="./images/page5.png" width="900"/>](page5.png)


#### 4.1.7 Check whether t_HIGH Flag is set under room temperature if t HIGH threshold = 23°C

    Steps to be followed :

    a. Press 0 to reset the sensor to its default power-up register state.

    b. Press 5 to open the Over-Temperature Configuration menu.

    c. When prompted to modify the settings, select "Yes".

    d. Enter t_HIGH = 23, then press ENTER.

    e. Wait for 3 seconds to allow the new threshold to take effect.

    f. Press ENTER again.

    Result : The Over-Temperature Flag will be set if the room temperature exceeds 23°C.

[<img src="./images/page4.png" width="900"/>](page4.png)

#### 4.1.8 Fetch the room temperature from the sensor in high resolution.

    Steps to be followed :

    Press 6

    Result :

[<img src="./images/page6.png" width="800"/>](page6.png)

#### 4.1.9 Fetch the room temperature from the sensor in lower resolution.

    Steps to be followed :

    Press 7

    Result :

[<img src="./images/page7.png" width="800"/>](page7.png)

#### 4.1.10 Fetch Sensor's Manufacturer ID.

    Steps to be followed :

    Press 8.

    Result :

[<img src="./images/page11.png" width="400"/>](page11.png)

#### 4.1.11 Continuous conversion with IBI and non-latch mode (only in I3C Mode)

    Steps to be folowed :

    a. Press 2 and set the operating mode to Continuous Conversion with a conversion rate of 8 Hz.

    b. Press 3 and choose Non-Latch as the event latching mode.

    c. Press 4 and set tLOW = 35°C.

    d. Wait for 3 seconds to allow the settings to take effect.

    e. Press ENTER to exit the configuration menu.

    f. Press ENTER three times again.

    Results:

        - If the room temperature falls below 35°C, an IBI (In-Band Interrupt) is generated.

        - The Under-Temperature flag is set.

        - IBI events are not triggered repeatedly at the end of each continuous conversion cycle.

        - This behavior indicates that the Under-Temperature flag is not cleared during each register read.

        - Therefore, the sensor is confirmed to be operating in Non-Latch mode.

[<img src="./images/page8.png" width="900"/>](page5.png)

#### 4.1.12 Continuous conversion with IBI and latch mode (only in I3C Mode)

    Steps to be folowed :

    a. Press 2 and set the operating mode to Continuous Conversion with a conversion rate of 8 Hz.

    b. Press 3 and choose "Latch" as the event latching mode.

    c. Press 4 and set tLOW = 35°C.

    d. Wait for 3 seconds to allow the settings to take effect.

    e. Press ENTER to exit the configuration menu.

    f. Press ENTER three times again.

    Results:

        - If the room temperature is below 35°C, an IBI will be generated.

        - And the Under-Temperature flag will be set.

        - IBI events will be repeatedly triggered at the end of each contionous conversion. 

        - Indicating that Under-Temperature flag gets cleared in every register read check.

        - Hence the sensor operating in latch mode.

[<img src="./images/page9.png" width="900"/>](page5.png)

#### 4.1.13 CCC Commands Execution (only in I3C Mode)


    Steps to be folowed :

    a. Press 0

    b. Press 1, 2, 3, or 4

    Results:

[<img src="./images/PID.png" width="600"/>](PID.png)

[<img src="./images/BCR.png" width="350"/>](BCR.png)

[<img src="./images/DCR.png" width="350"/>](DCR.png)

[<img src="./images/DevStatus.png" width="400"/>](DevStatus.png)

### 4.2 GUI (Graphical User Interface) <a name="graphical-user-interface"></a>



[<img src="./images/GUI.png" width="1000"/>](GUI.png)

#### 4.2.0 Connect.

    a. Select Sensor then Press Connect : It could be seen that all buttons are enabled for use.

    b. Select the appropriate Base Board and Bus

    c. The remaining settings will be available only those are common and only for I2C Bus.

    d. Hint: I3C features are disabled

[<img src="./images/GUI0.png" width="1000"/>](GUI0.png)

#### 4.2.1 Reset the sensor to default power-up values (only in I2C Mode)

    Steps to Follow:

    a. Press Reset Button

    Result : Operation Mode = Continuous Conversion, Conversion Rate = 0.25 Hz, Latch Mode = Non-latch Mode, t LOW = -10.0000 and t HIGH = 60.0000 changed to power-up values.

[<img src="./images/GUI1.png" width="1000"/>](GUI1.png)

[<img src="./images/GUI2.png" width="1000"/>](GUI2.png)

#### 4.2.2 Modify sensor's Configuration

    Steps to be followed :

    a. Select Operation Mode, Conversion Rate and Latch Mode 
    
    b. Press Apply



#### 4.2.3 Check whether t_LOW Flag is set under room temperature when t LOW threshold = 35°C

    a. type t LOW = 35 and press Apply

    b. Select Operation Mode as Continuous Conversion and Press Apply


    Result : The Under-Temperature Flag will be set since the Temperature is below 35°C

[<img src="./images/GUI3.png" width="1000"/>](GUI3.png)


#### 4.2.4 Check room temperature

    a. Press Read to read Temperature

[<img src="./images/GUI4.png" width="1000"/>](GUI4.png)

#### 4.2.5 Fetch Sensor's Manufacturer ID.

    Press Get Sensor Manufacturer ID

    Result :

[<img src="./images/GUI5.png" width="1000"/>](GUI5.png)

#### 4.2.6 Check IBI Response in Non-Latch Mode/Latch Mode

    Steps to be folowed :

    a. Flash firmware with i3c configured.

    b. Set t LOW = 29°C and Press Apply

    c. And check Room temperature

    d. Check the behaviour in Latch mOde as well as Non latch Mode.

    Results:

        - If the room temperature falls below 29°C, an IBI (In-Band Interrupt) is generated.

        - The Under-Temperature flag is set.

        - IBI events blinked just once - Non latch Mode

        - IBI events blinked multiple times  - Latch Mode


[<img src="./images/GUI8.png" width="1000"/>](GUI8.png)

[<img src="./images/GUI9.png" width="1000"/>](GUI8.png)

#### 4.2.7 CCC Commands Execution (only in I3C Mode)


    Steps to be folowed :

    a. Press Fetch All 

    Results:

[<img src="./images/GUI7.png" width="1000"/>](GUI7.png)


## 5. Know Limation <a name="step5"></a>
  - GUI cannot capture the IBI blinking in continous mode when frequency is above 4Hz


## 6. Support<a name="step6"></a>

#### Project Metadata

<!----- Boards ----->
[![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;MCXA153-blue)]()
[![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;MCXN947-blue)]()

<!----- Categories ----->
[![Category badge](https://img.shields.io/badge/Category-IoT-yellowgreen)](https://github.com/search?q=org%3Anxp-appcodehub+low_power+in%3Areadme&type=Repositories)

<!----- Peripherals ----->
[![Peripheral badge](https://img.shields.io/badge/Peripheral-I3C-yellow)](https://github.com/search?q=org%3Anxp-appcodehub+i2c+in%3Areadme&type=Repositories)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-I2C-yellow)](https://github.com/search?q=org%3Anxp-appcodehub+i2c+in%3Areadme&type=Repositories)

<!----- Toolchains ----->
[![Toolchain badge](https://img.shields.io/badge/Toolchain-MCUXPRESSO%20IDE-orange)](https://github.com/search?q=org%3Anxp-appcodehub+mcux+in%3Areadme&type=Repositories)

Questions regarding the content/correctness of this example can be entered as Issues within this GitHub repository.

>**Warning**: For more general technical questions regarding NXP Microcontrollers and the difference in expected functionality, enter your questions on the [NXP Community Forum](https://community.nxp.com/)

[![Follow us on Youtube](https://img.shields.io/badge/Youtube-Follow%20us%20on%20Youtube-red.svg)](https://www.youtube.com/NXP_Semiconductors)
[![Follow us on LinkedIn](https://img.shields.io/badge/LinkedIn-Follow%20us%20on%20LinkedIn-blue.svg)](https://www.linkedin.com/company/nxp-semiconductors)
[![Follow us on Facebook](https://img.shields.io/badge/Facebook-Follow%20us%20on%20Facebook-blue.svg)](https://www.facebook.com/nxpsemi/)
[![Follow us on Twitter](https://img.shields.io/badge/X-Follow%20us%20on%20X-black.svg)](https://x.com/NXP)



## 7. Release Notes<a name="step7"></a>
| Version | Description / Update                           | Date                        |
|:-------:|------------------------------------------------|----------------------------:|
| 1.0     | Initial release on Application Code Hub        | September 26<sup>th</sup> 2025 |