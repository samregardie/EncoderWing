// #include "EncoderWing.h"

// extern bool updateDisplay;
// //Issues all our subscribes to Eos. When subscribed, Eos will keep us updated
// //with the latest values for a given parameter.
// void issueEosSubscribes()
// {
//   // Add a filter so we don't get spammed with unwanted OSC messages from Eos
//   OSCMessage filter("/eos/filter/add");
//   filter.add("/eos/out/param/*");
//   filter.add("/eos/out/ping");
//   SLIPSerial.beginPacket();
//   filter.send(SLIPSerial);
//   SLIPSerial.endPacket();

//   // subscribe to Eos pan & tilt updates
//   OSCMessage subPan("/eos/subscribe/param/pan");
//   subPan.add(SUBSCRIBE);
//   SLIPSerial.beginPacket();
//   subPan.send(SLIPSerial);
//   SLIPSerial.endPacket();

//   OSCMessage subTilt("/eos/subscribe/param/tilt");
//   subTilt.add(SUBSCRIBE);
//   SLIPSerial.beginPacket();
//   subTilt.send(SLIPSerial);
//   SLIPSerial.endPacket();
// }

// // void EosSubscribe(String param) {

// // }

// void sendOscMessage(const String &address, float value) {
//     OSCMessage msg(address.c_str());
//     msg.add(value);
//     SLIPSerial.beginPacket();
//     msg.send(SLIPSerial);
//     SLIPSerial.endPacket();
// }

// void parseOSCMessage(String& msg)
// {
//   // check to see if this is the handshake string
//   if (msg.indexOf(HANDSHAKE_QUERY) != -1)
//   {
//     // handshake string found!
//     SLIPSerial.beginPacket();
//     SLIPSerial.write((const uint8_t*)HANDSHAKE_REPLY.c_str(), (size_t)HANDSHAKE_REPLY.length());
//     SLIPSerial.endPacket();

//     // An Eos would do nothing until subscribed
//     // Let Eos know we want updates on some things
//     issueEosSubscribes();

//     updateDisplay = true;
//   }
//   else
//   {
//     // prepare the message for routing by filling an OSCMessage object with our message string
//     OSCMessage oscmsg;
//     oscmsg.fill((uint8_t*)msg.c_str(), (int)msg.length());
//     // route pan/tilt messages to the relevant update function

//     // Try the various OSC routes
//     if (oscmsg.route("/eos", parseEos))
//       return;
//   }
// }
  
  