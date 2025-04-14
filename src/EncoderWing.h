#ifndef ENCODER_H
#define ENCODER_H

#include <OSCBoards.h>
#include <OSCBundle.h>
#include <OSCData.h>
#include <OSCMatch.h>
#include <OSCMessage.h>
#include <OSCTiming.h>
#ifdef BOARD_HAS_USB_SERIAL
#include <SLIPEncodedUSBSerial.h>
extern SLIPEncodedUSBSerial SLIPSerial;
#else
#include <SLIPEncodedSerial.h>
extern SLIPEncodedSerial SLIPSerial;
#endif
//#include <LiquidCrystal.h>
#include <LiquidCrystal_I2C.h>
#include <string.h>


#include <Button.h>

/*******************************************************************************
   Macros and Constants
 ******************************************************************************/

#define VERSION_STRING      "0.4"


#define LCD_CHARS           16
#define LCD_LINES           2   // Currently assume at least 2 lines

// #define NEXT_BTN            6
// #define LAST_BTN            7
// #define SHIFT_BTN           8

#define SUBSCRIBE           ((int32_t)1)
#define UNSUBSCRIBE         ((int32_t)0)

#define EDGE_DOWN           ((int32_t)1)
#define EDGE_UP             ((int32_t)0)

#define FORWARD             0
#define REVERSE             1

// Change these values to switch which direction increase/decrease pan/tilt
#define PAN_DIR             FORWARD
#define TILT_DIR            FORWARD

// Use these values to make the encoder more coarse or fine.
// This controls the number of wheel "ticks" the device sends to the console
// for each tick of the encoder. 1 is the default and the most fine setting.
// Must be an integer.
#define SCALE               5

#define FINE_SCALE          10

#define SIG_DIGITS          3   // Number of significant digits displayed

#define OSC_BUF_MAX_SIZE    512

const String HANDSHAKE_QUERY = "ETCOSC?";
const String HANDSHAKE_REPLY = "OK";



//See displayScreen() below - limited to 10 chars (after 6 prefix chars)




// Change these values to alter how long we wait before sending an OSC ping
// to see if Eos is still there, and then finally how long before we
// disconnect and show the splash screen
// Values are in milliseconds
#define PING_AFTER_IDLE_INTERVAL    2500
#define TIMEOUT_AFTER_IDLE_INTERVAL 5000

enum WHEEL_TYPE { PAN, TILT, RED, GREEN, BLUE, CYAN, MAGENTA, YELLOW, ZOOM, EDGE, IRIS };
enum WHEEL_MODE { COARSE, FINE };

typedef struct
{
  uint8_t pinA;
  uint8_t pinB;
  int pinAPrevious;
  int pinBPrevious;
  float pos;
  uint8_t direction;
}Encoder;

typedef struct {
  char *name;
  int category;
  float value;
} param_t;

extern Encoder wheel1;
extern Encoder wheel2;
extern Encoder wheel3;
extern Encoder wheel4;

//button pins
#define BUT1 48
#define BUT2 49
#define BUT3 50
#define BUT4 51
#define BUT5 52
#define BUT6 53




void issueEosSubscribes();
//void parseFloatPanUpdate(OSCMessage& msg, int addressOffset);
//void parseFloatTiltUpdate(OSCMessage& msg, int addressOffset);
//void parseFloatUpdate(OSCMessage& msg, int wheelNum);
void parseFocusUpdate(OSCMessage &msg);
void parseActiveWheels(OSCMessage &msg);
void parseEos(OSCMessage& msg, int addressOffset);
void parseOSCMessage(String& msg);
void displayStatus(uint8_t screen);
void initEncoder(Encoder* encoder, uint8_t pinA, uint8_t pinB, uint8_t direction);
int8_t updateEncoder(Encoder* encoder);
void sendOscMessage(const String &address, float value);
void sendWheelMove(WHEEL_TYPE type, float ticks);
void sendKeyPress(bool down, const String &key);
void checkButtons();
void timeOutCheck();
void freeParamList();

extern bool connected;
extern bool updateDisplay;
extern unsigned long lastMessageRxTime;
extern bool timeoutPingSent;


#endif