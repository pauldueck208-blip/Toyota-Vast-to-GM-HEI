# Toyota-Vast-to-GM-HEI
Board and code that interfaces between a GM HEI 8 pin and a 22re to replace the factory igniter.

# How the Toyota Signal Works
Toyota decided to use switched ground for the NE and IGF signals. The IGT signal is switched positive. Also, the NE and IGT voltage is higher than 5v, melting Arduinos if plugged directly in.

# How the GM Signal Works
GM uses switched positive for the crank position signal, and receives a switched positive advance signal. These signals are 5v. Unsurprisingly, the HEI 8 pin does not have a similar signal to IGF. To get the HEI to do advance, 5v must be applied to the B pin. I found though testing, that permanently powering pin B will not let the truck start.

# How to Make Them Work Together
1. Have the HEI switch a transistor to activate NE.
2. Have the IGT signal wire straight into the HEI.
3. Program an Attiny to power a transistor to send the IGF signal.
4. Also have the Attiny verify whether IGT is safe to use, and send power to the HEI B pin.
