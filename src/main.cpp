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

Button P1(BUT1);
Button P2(BUT2);
Button P3(BUT3);
Button P4(BUT4);
Button P5(BUT5);
Button P6(BUT6);


unsigned long lastMessageRxTime = 0;
bool timeoutPingSent = false;
bool connected = false;
bool updateDisplay = false;

typedef enum { RGB, CMY, FOCUS, FORM} paramMode;

Encoder wheel1;
Encoder wheel2;
Encoder wheel3;
Encoder wheel4;

paramMode mode = FOCUS;
WHEEL_MODE wheelMode = COARSE;

param_t **paramList = nullptr;
size_t pLength = 0;

void channelChanged(){
    
}

bool inParamList(char* param) {
    for (size_t i = 0; i < pLength; i++) {
        if (strcmp(param, paramList[i]->name) == 0) return true;
    }
    return false;
    
}



void parseActiveWheel(OSCMessage &msg) {
    param_t *p = new param_t;
    char buf[16];
    msg.getString(0, buf);
    char *token = strtok(buf, " ");
    token[0] = tolower(token[0]);
    
    strncpy(p->name, token, 16);
    if (inParamList(p->name)) {
        delete(p);
        return;
    }
    p->category = msg.getInt(1);
    p->value = msg.getFloat(2);
    paramList[pLength++] = p;
    displayStatus();
}

void freeParamList() {
    for (size_t i = 0; i < pLength; i++) {
        delete paramList[i];            
    }
    delete[] paramList;
    pLength = 0;
}

void updateWheel(Encoder* wheel, OSCMessage& msg) {
    wheel->pos = msg.getOSCData(0)->getFloat();
    updateDisplay = true;
}

void parseEncoderUpdate(OSCMessage &msg) {
    const char* addr = msg.getAddress();  // retrieve the full OSC address string

    
    switch(mode) {
        case FOCUS:
            if (strstr(addr, "/pan") != NULL) {
                updateWheel(&wheel1, msg);
            }
            else if (strstr(addr, "/tilt") != NULL) {
                updateWheel(&wheel2, msg);
            }
            break;
        case RGB:
            if (strstr(addr, "/red") != NULL) {
                updateWheel(&wheel1, msg);
            }
            else if (strstr(addr, "/green") != NULL) {
                updateWheel(&wheel2, msg);
            }
            else if (strstr(addr, "/blue") != NULL) {
                updateWheel(&wheel3, msg);
            }
            break;
        case CMY:
            if (strstr(addr, "/cyan") != NULL) {
                updateWheel(&wheel1, msg);
            }
            else if (strstr(addr, "/magenta") != NULL) {
                updateWheel(&wheel2, msg);
            }
            else if (strstr(addr, "/yellow") != NULL) {
                updateWheel(&wheel3, msg);
            }
            break;
        case FORM:
            if (strstr(addr, "/zoom") != NULL) {
                updateWheel(&wheel1, msg);
            }
            else if (strstr(addr, "/edge") != NULL) {
                updateWheel(&wheel2, msg);
            }
            else if (strstr(addr, "/iris") != NULL) {
                updateWheel(&wheel3, msg);
            }
            break;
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
        L1.print("SamBox v" VERSION_STRING);
        L2.setCursor(0, 0);
        L2.print("Waiting to");
        L2.setCursor(0, 1);
        L2.print("connect....");
    }
    else {
        // put the cursor at the begining of the first line
        L1.setCursor(0, 0);
        L2.setCursor(0, 0);
        L3.setCursor(0, 0);

        switch (mode) {
            case FOCUS:
                L1.print("Pan: ");
                L2.print("Tilt: ");

                L1.print(wheel1.pos, SIG_DIGITS);        
                L2.print(wheel2.pos, SIG_DIGITS);
                break;
            case RGB:
                L1.print("Red: ");
                L2.print("Green: ");
                L3.print("Blue: ");

                L1.print(wheel1.pos, SIG_DIGITS);        
                L2.print(wheel2.pos, SIG_DIGITS);
                L3.print(wheel3.pos, SIG_DIGITS);
                break;
            case CMY:
                L1.print("Cyan: ");
                L2.print("Magenta: ");
                L3.print("Yellow: ");

                L1.print(wheel1.pos, SIG_DIGITS);        
                L2.print(wheel2.pos, SIG_DIGITS);
                L3.print(wheel3.pos, SIG_DIGITS);
                break;
            case FORM:
                L1.print("Zoom: ");
                L2.print("Edge: ");
                L3.print("Iris: ");

                L1.print(wheel1.pos, SIG_DIGITS);        
                L2.print(wheel2.pos, SIG_DIGITS);
                L3.print(wheel3.pos, SIG_DIGITS);
                break;
       
        }
    }
  updateDisplay = false;
}



void sendWheelMove(WHEEL_TYPE type, float ticks)
{
    if (connected) {
        String wheelMsg("/eos/wheel");

    if (P6.read() == Button::PRESSED) {
        wheelMode = FINE;
        wheelMsg.concat("/fine");
    }
    else {
        wheelMode = COARSE;
        wheelMsg.concat("/coarse");
    }
    String msg;
    switch (type) {
        case PAN:
            msg = "/pan";
            break;
        case TILT:
            msg = "/tilt";
            break;
        case RED:
            msg = "/red";
            break;
        case GREEN:
            msg = "/green";
            break;
        case BLUE:
            msg = "/blue";
            break;
        case CYAN:
            msg = "/cyan";
            break;
        case MAGENTA:
            msg = "/magenta";
            break;
        case YELLOW:
            msg = "/yellow";
            break;
        case ZOOM:
            msg = "/zoom";
            break;
        case EDGE:
            msg = "/edge";
            break;
        case IRIS:
            msg = "/iris";
            break;
        default:
            return;
    }
    wheelMsg.concat(msg.c_str());
    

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

  paramList = new param_t*[MAX_PARAMS];
  pLength = 0;

  // If it's an Eos, request updates on some things
  issueEosSubscribes();

  initEncoder(&wheel1, 3, 32, FORWARD);
  initEncoder(&wheel2, 2, 29, FORWARD);
  initEncoder(&wheel3, 18, 26, FORWARD);
  initEncoder(&wheel4, 19, 23, FORWARD);

  P1.begin();
  P2.begin();
  P3.begin();
  P4.begin();
  P5.begin();
  P6.begin();
  

  L1.init();
  L1.backlight();
  L2.init();
  L2.backlight();
  L3.init();
  L3.backlight();
  L4.init();
  L4.backlight();

  displayStatus();

  
}


void loop()
{

    if (P1.pressed()) {
        mode = FOCUS;
        displayStatus();
    }
    if (P2.pressed()) {
        if (mode == RGB) mode = CMY;
        else mode = RGB;
        displayStatus();
    }
    if (P3.pressed()) {
        mode = FORM;
        displayStatus();
    }
    


  static String curMsg;
  int size;
  // get the updated state of each encoder
  int32_t motion1 = updateEncoder(&wheel1);
  int32_t motion2 = updateEncoder(&wheel2);
  int32_t motion3 = updateEncoder(&wheel3);

  // Scale the result by a scaling factor
  motion1 *= SCALE;
  motion2 *= SCALE;
  motion3 *= SCALE;

  if (wheelMode == FINE) {
    motion1 *= FINE_SCALE;
    motion2 *= FINE_SCALE;
    motion3 *= FINE_SCALE;
  }

  // check for button updates - to add
  //checkButtons();

  // now update our wheels

    switch (mode) {
        case FOCUS:
            if (motion1 != 0)
                sendWheelMove(PAN, motion1);
            if (motion2 != 0)
                sendWheelMove(TILT, motion2);
            break;
        case RGB:
            if (motion1 != 0)
                sendWheelMove(RED, motion1);
            if (motion2 != 0)
                sendWheelMove(GREEN, motion2);
            if (motion3 != 0)
                sendWheelMove(BLUE, motion3);
            break;
        case CMY:
            if (motion1 != 0)
                sendWheelMove(CYAN, motion1);
            if (motion2 != 0)
                sendWheelMove(MAGENTA, motion2);
            if (motion3 != 0)
                sendWheelMove(YELLOW, motion3);
            break;
        case FORM:
            if (motion1 != 0)
                sendWheelMove(ZOOM, motion1);
            if (motion2 != 0)
                sendWheelMove(EDGE, motion2);
            if (motion3 != 0)
                sendWheelMove(IRIS, motion3);
            break;
    }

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