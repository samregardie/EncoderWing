// #ifndef ENCODER_H
// #define ENCODER_H

// #include <Arduino.h>
// #include <Encoder.h>
// #include <OSCBoards.h>
// #include <OSCBundle.h>
// #include <OSCData.h>
// #include <OSCMatch.h>
// #include <OSCMessage.h>
// #include <OSCTiming.h>
// #ifdef BOARD_HAS_USB_SERIAL
// #include <SLIPEncodedUSBSerial.h>
// extern SLIPEncodedUSBSerial SLIPSerial;
// #else
// #include <SLIPEncodedSerial.h>
// extern SLIPEncodedSerial SLIPSerial;
// #endif
// #include <string.h>
// #include <Wire.h>
// #include <LiquidCrystal_I2C.h>


// #define SIG_DIGITS 3
// #define OSC_BUF_MAX_SIZE 512

// #define SUBSCRIBE           ((int32_t)1)
// #define UNSUBSCRIBE         ((int32_t)0)

// const String HANDSHAKE_QUERY = "ETCOSC?";
// const String HANDSHAKE_REPLY = "OK";

// #define PING_AFTER_IDLE_INTERVAL 5 //originally 2500
// #define TIMEOUT_AFTER_IDLE_INTERVAL 10 //originally 5000

// void displayStatus();
// void issueEosSubscribes();
// void parseFloatPanUpdate(OSCMessage& msg, int addressOffset);
// void parseFloatTiltUpdate(OSCMessage& msg, int addressOffset);
// void parseEos(OSCMessage& msg, int addressOffset);
// void sendOscMessage(const String &address, float value);
// void parseOSCMessage(String& msg);


// #endif