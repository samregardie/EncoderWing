#include "EncoderWing.h"

#ifdef BOARD_HAS_USB_SERIAL
SLIPEncodedUSBSerial SLIPSerial(thisBoardsSerialUSB);
#else
SLIPEncodedSerial SLIPSerial(Serial);
#endif

// initialize the library with the numbers of the interface pins
LiquidCrystal_I2C L1(0x23,16,2);
LiquidCrystal_I2C L2(0x25,16,2);
LiquidCrystal_I2C L3(0x27,16,2);
LiquidCrystal_I2C L4(0x26,16,2);


//ConsoleType connectedToConsole = ConsoleNone;
unsigned long lastMessageRxTime = 0;
bool timeoutPingSent = false;
bool connected = false;
bool updateDisplay = false;

Encoder wheel1;
Encoder wheel2;
Encoder wheel3;
Encoder wheel4;

void updateWheel(Encoder* wheel, OSCMessage& msg) {
    wheel->pos = msg.getOSCData(0)->getFloat();
    updateDisplay = true;
}

void parseFloatUpdateUnified(OSCMessage &msg) {
    const char* addr = msg.getAddress();  // retrieve the full OSC address string

    // Check if the address contains "pan" or "tilt" (or other identifiers for additional wheels)
    if (strstr(addr, "/pan") != NULL) {
        updateWheel(&wheel1, msg);
    }
    else if (strstr(addr, "/tilt") != NULL) {
        updateWheel(&wheel2, msg);
    }
    else {
        // Optionally handle unmatched addresses or log an error
    }
}






void displayStatus()
{
    L1.clear();
    L2.clear();
    L3.clear();
    L4.clear();

    if (!connected) {
        L1.setCursor(0, 0);
        L1.print("SamBox v0.2");
        L2.setCursor(0, 0);
        L2.print("Waiting to");
        L2.setCursor(0, 1);
        L2.print("connect....");
    }
    else {
        // put the cursor at the begining of the first line
        L1.setCursor(0, 0);
        L1.print("Pan:  ");
        L1.print(wheel1.pos, SIG_DIGITS);

        // put the cursor at the begining of the second line
        L2.setCursor(0, 0);
        L2.print("Tilt: ");
        L2.print(wheel2.pos, SIG_DIGITS);
    }

  updateDisplay = false;
}



void sendWheelMove(WHEEL_TYPE type, float ticks)
{
    if (connected) {
        String wheelMsg("/eos/wheel");

    if (digitalRead(SHIFT_BTN) == LOW)
        wheelMsg.concat("/fine");
    else
        wheelMsg.concat("/coarse");

    if (type == PAN)
        wheelMsg.concat("/pan");
    else if (type == TILT)
        wheelMsg.concat("/tilt");
    else
        // something has gone very wrong
        return;

    sendOscMessage(wheelMsg, ticks);
    }
}


void setup()
{
  SLIPSerial.begin(115200);
  // This is a hack around an Arduino bug. It was taken from the OSC library
  //examples
#ifdef BOARD_HAS_USB_SERIAL
  while (!SerialUSB);
#else
  while (!Serial);
#endif

  // This is necessary for reconnecting a device because it needs some time
  // for the serial port to open. The handshake message may have been sent
  // from the console before #lighthack was ready

  SLIPSerial.beginPacket();
  SLIPSerial.write((const uint8_t*)HANDSHAKE_REPLY.c_str(), (size_t)HANDSHAKE_REPLY.length());
  SLIPSerial.endPacket();

  // If it's an Eos, request updates on some things
  issueEosSubscribes();

  initEncoder(&wheel1, 3, 32, FORWARD);
  initEncoder(&wheel2, 2, 29, FORWARD);
  initEncoder(&wheel3, 18, 26, FORWARD);
  initEncoder(&wheel4, 19, 23, FORWARD);

  L1.init();
  L1.backlight();
  L2.init();
  L2.backlight();
  L3.init();
  L4.init();

  pinMode(NEXT_BTN, INPUT_PULLUP);
  pinMode(LAST_BTN, INPUT_PULLUP);
  pinMode(SHIFT_BTN, INPUT_PULLUP);

  displayStatus();
}


void loop()
{
  static String curMsg;
  int size;
  // get the updated state of each encoder
  int32_t motion1 = updateEncoder(&wheel1);
  int32_t motion2 = updateEncoder(&wheel2);

  // Scale the result by a scaling factor
  motion1 *= SCALE;
  motion2 *= SCALE;

  // check for button updates - to add
  checkButtons();

  // now update our wheels
  if (motion1 != 0)
    sendWheelMove(PAN, motion1);

  if (motion2 != 0)
    sendWheelMove(TILT, motion2);



  // Then we check to see if any OSC commands have come from Eos
  // and update the display accordingly.
  size = SLIPSerial.available();
  if (size > 0)
  {
    // Fill the msg with all of the available bytes
    while (size--)
      curMsg += (char)(SLIPSerial.read());
  }
  if (SLIPSerial.endofPacket())
  {
    parseOSCMessage(curMsg);
    lastMessageRxTime = millis();
    timeoutPingSent = false;
    curMsg = String();
  }

  if (lastMessageRxTime > 0) 
    timeOutCheck();

  if (updateDisplay)
    displayStatus();
}