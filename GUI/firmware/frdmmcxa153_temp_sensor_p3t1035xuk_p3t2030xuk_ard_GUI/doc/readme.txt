Hardware requirements
===================
- C USB cable
- FRDM-MCXN947 or FRDM-MCXA153 board
- P3T1035XUK or P3T2030XUK  board

Prepare the Demo
===============
1.  Connect a USB cable between the host PC and the USB port on the target board.
2.  Open a serial terminal with the following settings:
    - 115200 baud rate
    - 8 data bits
    - No parity
    - One stop bit
    - No flow control
3.  Download the program to the target board.
4.  Either press the reset button on your board or launch the debugger in your IDE to begin running the demo.

 Note : By default I3C Controller operates in interrupt mode, to switch into EDMA / DMA mode Change RTE_I3C_DMA_EN = 1 under board/RTE_Device.h

P3T1035XUK or P3T2030XUK  board Board settings (Jumpers)
============
JP1 - 2 and 3 Connect
JP2 - 2 and 3 Connect
JP3 - 2 and 3 Connect


FRDM-MCXN947 Solderings
============
To switch between I²C and I³C communication modes, review the configuration of SJ14 and SJ15 and resolder them accordingly.


LOGS:

  ISSDK Main Page - P3T1035xUK or P3T2030xUK -

  Demo application - Temperature sensor controlled via i2c or i3c -

0 Reset sensor profile to power up values

1 View sensor's device settings.

2 View/Modify sensor's communication interface

3 View/Modify sensor's operating mode

4 Control the sensor's event latch setting.

5 View or change the sensor's tLOW temperature limit.

6 View or change the sensor's tHIGH temperature limit.

7 View high-resolution temperature readings from the sensor.

8 View low-resolution temperature readings from the sensor.

9 Retrieve the sensor's manufacturer ID.

Hint: press your choice :   ISSDK Main Page - P3T1035xUK or P3T2030xUK -

  Demo application - Temperature sensor controlled via i2c or i3c -

0 Reset sensor profile to power up values

1 View sensor's device settings.

2 View/Modify sensor's communication interface

3 View/Modify sensor's operating mode

4 Control the sensor's event latch setting.

5 View or change the sensor's tLOW temperature limit.

6 View or change the sensor's tHIGH temperature limit.

7 View high-resolution temperature readings from the sensor.

8 View low-resolution temperature readings from the sensor.

9 Retrieve the sensor's manufacturer ID.

Hint: press your choice :

  sensor is currently using the I²C communication interface

  Modify sensor's communication interface :

0 I2C

1 I3C

2 I3C operating in I2C compatibility mode

Hint: press your choice :

  sensor's communication interface modified to I3C

Hint: Press ENTER

  ISSDK Main Page - P3T1035xUK or P3T2030xUK -

  Demo application - Temperature sensor controlled via i2c or i3c -

1 View sensor's device settings.

2 View/Modify sensor's communication interface

3 View/Modify sensor's operating mode

4 Control the sensor's event latch setting.

5 View or change the sensor's tLOW temperature limit.

6 View or change the sensor's tHIGH temperature limit.

7 View high-resolution temperature readings from the sensor.

8 View low-resolution temperature readings from the sensor.

9 Retrieve the sensor's manufacturer ID.

Hint: press your choice :

  sensor operational mode = continuous-conversion mode with conversion rate = 0.25 Hz

  Modify sensor's operational mode :

1 shutdown mode

2 one-shot

3 continuous conversion mode

Hint: press your choice :

  Modify sensor's conversion rate for continuous conversion mode

1 0.25 Hz

2 1.0 Hz

3 4.0 Hz

4 8.0 Hz

Hint: press your choice :

  senosor's operational mode modified to continuous conversion mode and conversion rate = 8.0 Hz

Hint: Press ENTER

  ISSDK Main Page - P3T1035xUK or P3T2030xUK -

  Demo application - Temperature sensor controlled via i2c or i3c -

1 View sensor's device settings.

2 View/Modify sensor's communication interface

3 View/Modify sensor's operating mode

4 Control the sensor's event latch setting.

5 View or change the sensor's tLOW temperature limit.

6 View or change the sensor's tHIGH temperature limit.

7 View high-resolution temperature readings from the sensor.

8 View low-resolution temperature readings from the sensor.

9 Retrieve the sensor's manufacturer ID.

Hint: press your choice :

  sensor's tLOW threshold  = 20.0000°C

  Modify the sensor's tLOW threshold ? Press (Y/N):

  type sensor's new temperature tLOW threshold, ranging from -40 °C to +125 °C and press ENTER: 35

  sensor's t_LOW set to 35.0000°C

Hint: Press ENTER

  in-band-interrupt received from sensor

  under temperature flag is set

Hint: Press ENTER

  ISSDK Main Page - P3T1035xUK or P3T2030xUK -

  Demo application - Temperature sensor controlled via i2c or i3c -

1 View sensor's device settings.

2 View/Modify sensor's communication interface

3 View/Modify sensor's operating mode

4 Control the sensor's event latch setting.

5 View or change the sensor's tLOW temperature limit.

6 View or change the sensor's tHIGH temperature limit.

7 View high-resolution temperature readings from the sensor.

8 View low-resolution temperature readings from the sensor.

9 Retrieve the sensor's manufacturer ID.

Hint: press your choice :

Hint: Press ENTER

  under temperature flag is set

Hint: Press ENTER

  ISSDK Main Page - P3T1035xUK or P3T2030xUK -

  Demo application - Temperature sensor controlled via i2c or i3c -

1 View sensor's device settings.

2 View/Modify sensor's communication interface

3 View/Modify sensor's operating mode

4 Control the sensor's event latch setting.

5 View or change the sensor's tLOW temperature limit.

6 View or change the sensor's tHIGH temperature limit.

7 View high-resolution temperature readings from the sensor.

8 View low-resolution temperature readings from the sensor.

9 Retrieve the sensor's manufacturer ID.

Hint: press your choice :

Hint: Press ENTER

  under temperature flag is set

Hint: Press ENTER

  ISSDK Main Page - P3T1035xUK or P3T2030xUK -

  Demo application - Temperature sensor controlled via i2c or i3c -

1 View sensor's device settings.

2 View/Modify sensor's communication interface

3 View/Modify sensor's operating mode

4 Control the sensor's event latch setting.

5 View or change the sensor's tLOW temperature limit.

6 View or change the sensor's tHIGH temperature limit.

7 View high-resolution temperature readings from the sensor.

8 View low-resolution temperature readings from the sensor.

9 Retrieve the sensor's manufacturer ID.

Hint: press your choice :

Hint: Press ENTER

  under temperature flag is set

Hint: Press ENTER

  ISSDK Main Page - P3T1035xUK or P3T2030xUK -

  Demo application - Temperature sensor controlled via i2c or i3c -

1 View sensor's device settings.

2 View/Modify sensor's communication interface

3 View/Modify sensor's operating mode

4 Control the sensor's event latch setting.

5 View or change the sensor's tLOW temperature limit.

6 View or change the sensor's tHIGH temperature limit.

7 View high-resolution temperature readings from the sensor.

8 View low-resolution temperature readings from the sensor.

9 Retrieve the sensor's manufacturer ID.

Hint: press your choice :

Hint: Press ENTER

  under temperature flag is set

Hint: Press ENTER

  ISSDK Main Page - P3T1035xUK or P3T2030xUK -

  Demo application - Temperature sensor controlled via i2c or i3c -

1 View sensor's device settings.

2 View/Modify sensor's communication interface

3 View/Modify sensor's operating mode

4 Control the sensor's event latch setting.

5 View or change the sensor's tLOW temperature limit.

6 View or change the sensor's tHIGH temperature limit.

7 View high-resolution temperature readings from the sensor.

8 View low-resolution temperature readings from the sensor.

9 Retrieve the sensor's manufacturer ID.

Hint: press your choice :   ISSDK Main Page - P3T1035xUK or P3T2030xUK -

  Demo application - Temperature sensor controlled via i2c or i3c -

0 Reset sensor profile to power up values

1 View sensor's device settings.

2 View/Modify sensor's communication interface

3 View/Modify sensor's operating mode

4 Control the sensor's event latch setting.

5 View or change the sensor's tLOW temperature limit.

6 View or change the sensor's tHIGH temperature limit.

7 View high-resolution temperature readings from the sensor.

8 View low-resolution temperature readings from the sensor.

9 Retrieve the sensor's manufacturer ID.

Hint: press your choice :

  sensor is currently using the I²C communication interface

  Modify sensor's communication interface :

0 I2C

1 I3C

2 I3C operating in I2C compatibility mode

Hint: press your choice :

  sensor's communication interface modified to I3C

Hint: Press ENTER

  ISSDK Main Page - P3T1035xUK or P3T2030xUK -

  Demo application - Temperature sensor controlled via i2c or i3c -

1 View sensor's device settings.

2 View/Modify sensor's communication interface

3 View/Modify sensor's operating mode

4 Control the sensor's event latch setting.

5 View or change the sensor's tLOW temperature limit.

6 View or change the sensor's tHIGH temperature limit.

7 View high-resolution temperature readings from the sensor.

8 View low-resolution temperature readings from the sensor.

9 Retrieve the sensor's manufacturer ID.

Hint: press your choice :

  sensor operational mode = continuous-conversion mode with conversion rate = 0.25 Hz

  Modify sensor's operational mode :

1 shutdown mode

2 one-shot

3 continuous conversion mode

Hint: press your choice :

  Modify sensor's conversion rate for continuous conversion mode

1 0.25 Hz

2 1.0 Hz

3 4.0 Hz

4 8.0 Hz

Hint: press your choice :

  senosor's operational mode modified to continuous conversion mode and conversion rate = 8.0 Hz

Hint: Press ENTER

  ISSDK Main Page - P3T1035xUK or P3T2030xUK -

  Demo application - Temperature sensor controlled via i2c or i3c -

1 View sensor's device settings.

2 View/Modify sensor's communication interface

3 View/Modify sensor's operating mode

4 Control the sensor's event latch setting.

5 View or change the sensor's tLOW temperature limit.

6 View or change the sensor's tHIGH temperature limit.

7 View high-resolution temperature readings from the sensor.

8 View low-resolution temperature readings from the sensor.

9 Retrieve the sensor's manufacturer ID.

Hint: press your choice :

  sensor operational mode = continuous-conversion mode with conversion rate = 8.0 Hz

  Modify sensor's operational mode :

1 shutdown mode

2 one-shot

3 continuous conversion mode

Hint: press your choice :

  exited sub-page without changing sensor's operational mode

Hint: Press ENTER

  ISSDK Main Page - P3T1035xUK or P3T2030xUK -

  Demo application - Temperature sensor controlled via i2c or i3c -

1 View sensor's device settings.

2 View/Modify sensor's communication interface

3 View/Modify sensor's operating mode

4 Control the sensor's event latch setting.

5 View or change the sensor's tLOW temperature limit.

6 View or change the sensor's tHIGH temperature limit.

7 View high-resolution temperature readings from the sensor.

8 View low-resolution temperature readings from the sensor.

9 Retrieve the sensor's manufacturer ID.

Hint: press your choice :

  sensor is in non-latch mode

  sensor event latch setting:

1 set non-latch mode

2 set latch mode

Hint: press your choice :

  sensor event programmed for latch mode

Hint: Press ENTER

  ISSDK Main Page - P3T1035xUK or P3T2030xUK -

  Demo application - Temperature sensor controlled via i2c or i3c -

1 View sensor's device settings.

2 View/Modify sensor's communication interface

3 View/Modify sensor's operating mode

4 Control the sensor's event latch setting.

5 View or change the sensor's tLOW temperature limit.

6 View or change the sensor's tHIGH temperature limit.

7 View high-resolution temperature readings from the sensor.

8 View low-resolution temperature readings from the sensor.

9 Retrieve the sensor's manufacturer ID.

Hint: press your choice :

  sensor's tLOW threshold  = 20.0000°C

  Modify the sensor's tLOW threshold ? Press (Y/N):

  type sensor's new temperature tLOW threshold, ranging from -40 °C to +125 °C and press ENTER: 35

  sensor's t_LOW set to 35.0000°C

Hint: Press ENTER

  in-band-interrupt received from sensor

  under temperature flag is set

Hint: Press ENTER

  ISSDK Main Page - P3T1035xUK or P3T2030xUK -

  Demo application - Temperature sensor controlled via i2c or i3c -

1 View sensor's device settings.

2 View/Modify sensor's communication interface

3 View/Modify sensor's operating mode

4 Control the sensor's event latch setting.

5 View or change the sensor's tLOW temperature limit.

6 View or change the sensor's tHIGH temperature limit.

7 View high-resolution temperature readings from the sensor.

8 View low-resolution temperature readings from the sensor.

9 Retrieve the sensor's manufacturer ID.

Hint: press your choice :

Hint: Press ENTER

  in-band-interrupt received from sensor

  under temperature flag is set

Hint: Press ENTER

===============