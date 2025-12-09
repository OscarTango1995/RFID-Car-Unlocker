// #include <Wire.h>
// #include <Arduino.h>
// void setup()
// {
//   Serial.begin(9600);
//   while (!Serial)
//   {
//     delay(10);
//   }

//   Wire.begin(); // Initialize I2C bus
//   Serial.println("I2C Scanner Starting...");
// }

// void loop()
// {
//   byte error, address;
//   int nDevices = 0;

//   Serial.println("\nScanning for I2C devices...");

//   for (address = 1; address < 127; address++)
//   {
//     // Try to communicate with the I2C device at this address
//     Wire.beginTransmission(address);
//     error = Wire.endTransmission();

//     if (error == 0)
//     {
//       Serial.print("I2C device found at address 0x");
//       if (address < 16)
//         Serial.print("0");
//       Serial.print(address, HEX);
//       Serial.println("  !");
//       nDevices++;
//     }
//     else if (error == 4)
//     {
//       Serial.print("Unknown error at address 0x");
//       if (address < 16)
//         Serial.print("0");
//       Serial.println(address, HEX);
//     }
//   }

//   if (nDevices == 0)
//   {
//     Serial.println("No I2C devices found\n");
//   }
//   else
//   {
//     Serial.print("Total I2C devices found: ");
//     Serial.println(nDevices);
//   }

//   delay(5000); // Wait 5 seconds before next scan
// }
