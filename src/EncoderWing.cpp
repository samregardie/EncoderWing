// #include "EncoderWing.h"

// #ifdef BOARD_HAS_USB_SERIAL
// SLIPEncodedUSBSerial SLIPSerial(thisBoardsSerialUSB);
// #else
// SLIPEncodedSerial SLIPSerial(Serial);
// #endif

// // Definitions & Declarations
// LiquidCrystal_I2C L1(0x23,16,2);
// LiquidCrystal_I2C L2(0x25,16,2);
// LiquidCrystal_I2C L3(0x27,16,2);
// LiquidCrystal_I2C L4(0x26,16,2);

// const int but1 = 48;
// const int but2 = 49;
// const int but3 = 50;
// const int but4 = 51;
// const int but5 = 52;
// const int but6 = 53;

// Encoder Wheel1(3, 32);
// Encoder Wheel2(2, 29);
// Encoder Wheel3(18, 26);
// Encoder Wheel4(19, 23);

// long pos1  = -999;
// long pos2 = -999;
// long pos3  = -999;
// long pos4 = -999;

// enum WHEEL_TYPE { TILT, PAN, CYAN, MAG, YEL, IRIS, EDGE, ZOOM, INTEN };
// enum WHEEL_MODE { COARSE, FINE };

// bool connected = false;

// int panMotion = 0;
// int tiltMotion = 0;
// unsigned long lastPanSendTime = 0;
// unsigned long lastTiltSendTime = 0;
// const unsigned long SEND_INTERVAL = 100; // Rate-limiting interval (milliseconds) originally 100

// unsigned long lastMessageRxTime = 0;
// bool timeoutPingSent = false;

// bool updateDisplay = false;

// void displayStatus(){
//   L1.clear();

//   if (!connected) {
//     L1.setCursor(0, 0);
//     L1.print("Waiting to connect");
//   }
//   else {
//     L1.setCursor(0, 0);
//     L1.print("Pan: ");
//     L1.print(pos1, SIG_DIGITS);

//     L2.setCursor(0, 0);
//     L2.print("Tilt: ");
//     L2.print(pos2, SIG_DIGITS);
//   }

  
// }



// //Given a valid OSCMessage (relevant to Pan/Tilt), we update our Encoder struct
//   //  with the new position information.

//   //  Parameters:
//   //   msg - The OSC message we will use to update our internal data
//   //   addressOffset - Unused (allows for multiple nested roots)
// void parseFloatPanUpdate(OSCMessage& msg, int addressOffset)
// {
//   Wheel1.write(msg.getOSCData(0)->getFloat());
//   updateDisplay = true;
// }

// void parseFloatTiltUpdate(OSCMessage& msg, int addressOffset)
// {
//   Wheel2.write(msg.getOSCData(0)->getFloat());
//   updateDisplay = true;
// }


// void parseEos(OSCMessage& msg, int addressOffset)
// {
//   // If we don't think we're connected, reconnect and subscribe
//   if (!connected)
//   {
//     issueEosSubscribes();
//     connected = true;
//     updateDisplay = true;
//   }

//   if (!msg.route("/out/param/pan", parseFloatPanUpdate, addressOffset))
//     msg.route("/out/param/tilt", parseFloatTiltUpdate, addressOffset);
// }




// void sendWheelMove(WHEEL_TYPE type, float ticks) {
//   //String wheelMsg("/eos/active/wheel");
//   String wheelMsg("/eos/wheel");

//   // if (type == INTEN)
//   //   wheelMsg.concat("/1");
//   if (type == PAN)
//     wheelMsg.concat("/pan");
//   else if (type == TILT)
//     wheelMsg.concat("/tilt");
//   else
//     return;

//   sendOscMessage(wheelMsg, ticks);
// }


// void setup() {
//   SLIPSerial.begin(115200);

//   #ifdef BOARD_HAS_USB_SERIAL
//     while (!SerialUSB);
//   #else
//     while (!Serial);
//   #endif

//   SLIPSerial.beginPacket();
//   SLIPSerial.write((const uint8_t*)HANDSHAKE_REPLY.c_str(), (size_t)HANDSHAKE_REPLY.length());
//   SLIPSerial.endPacket();

//   issueEosSubscribes();

//   pinMode(but1, INPUT_PULLUP);
//   pinMode(but2, INPUT_PULLUP);
//   pinMode(but3, INPUT_PULLUP);
//   pinMode(but4, INPUT_PULLUP);
//   pinMode(but5, INPUT_PULLUP);
//   pinMode(but6, INPUT_PULLUP);
  

//   L1.init();
//   L1.backlight();
//   L2.init();
//   L2.backlight();
//   L3.init();
//   L3.backlight();
//   L4.init();
//   L4.backlight();

//   displayStatus();
// }

// void loop() {

//   long new1, new2, new3, new4;
//   new1 = Wheel1.read();
//   new2 = Wheel2.read();
//   new3 = Wheel3.read();
//   new4 = Wheel4.read();

//   if (new1 != pos1) {
//     // L1.clear();
//     // L1.setCursor(0, 1);
//     // L1.print(new1);
//     sendWheelMove(PAN, pos1);
//     pos1 = new1;
//   }

//   if (new2 != pos2) {
//     // L2.clear();
//     // L2.setCursor(0, 1);
//     // L2.print(new2);
//     sendWheelMove(TILT, pos2);
//     pos2 = new2;
//   }

  
  
//   // Check for OSC messages
//   String curMsg;
//   int size = SLIPSerial.available();
//   if (size > 0) {
//     while (size--) {
//       curMsg += (char)(SLIPSerial.read());
//     }
//   }
//   if (SLIPSerial.endofPacket()) {
//         parseOSCMessage(curMsg);
//         lastMessageRxTime = millis();
//         timeoutPingSent = false;
//         curMsg = String();
//   }

//   if (lastMessageRxTime > 0)
//   {
//     unsigned long diff = millis() - lastMessageRxTime;
//     //We first check if it's been too long and we need to time out
//     if (diff > TIMEOUT_AFTER_IDLE_INTERVAL)
//     {
//       connected = false;
//       lastMessageRxTime = 0;
//       updateDisplay = true;
//       timeoutPingSent = false;
//     }

//     //It could be the console is sitting idle. Send a ping once to
//     // double check that it's still there, but only once after 2.5s have passed
//     if (!timeoutPingSent && diff > PING_AFTER_IDLE_INTERVAL)
//     {
//       OSCMessage ping("/eos/ping");
//       ping.add("SAMBOX_hello"); // This way we know who is sending the ping
//       SLIPSerial.beginPacket();
//       ping.send(SLIPSerial);
//       SLIPSerial.endPacket();
//       timeoutPingSent = true;
//     }
//   }

//   if (updateDisplay)
//     displayStatus();
  

// }

