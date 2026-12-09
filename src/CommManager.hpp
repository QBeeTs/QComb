#ifndef __CommManager_H
#define __CommManager_H

#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include <esp_wifi.h>

/*
We need to find a convention on errors. Temptatively
Err001 -> Command not valid
Err002 -> Device not valid
Err003 -> Invalid Float Value
Err004 -> Invalid Stringed value
Err005 -> Failed transmission via ESPNow 
*/

typedef struct MSGStruct {
    char Command[20];
    float Value;
} MSGStruct;

typedef struct MsgSerial {
    char CM[32];   // Command
    char DV[32];  // Device
    char VF[32];   // Value Float
    char VS[32];   // Value String  -> It exist to avoid annoying override of types with VF
} MsgSerial;

typedef struct ReplyESPNOW {
    char Command[20];
    bool Err;
    float Value;
} ReplyESPNOW;


class CommManager {
    public:
    // Key variables for stable reception of a message instance
        char startMarker = '<';  // Start Marker to identify the beginning of a message on the serial
        char endMarker = '>';   // End Marker to identify the end of a message on the serial
        char ch;    // Variable to store the latest character in the serial buffer
        int index = 0;
        char receivedChars[32]; // Received characters from the serial buffer
        bool RecvOn = false;    // Flag for a relevant message on the serial port. When True the message is tored
        bool NewMsg = false;    // Flag for signaling the presence of a new message ready for transmission to a QBeeT
        bool integrity[4] = {true, true, true, true};   // Array looking at the integrity of a message, at the moment not exploited

    // Key variables for composing a command from many messages instances
        MsgSerial RecvReply;    // A structure cointaning the 4 parts composing a message in char arrays from the QHive
        MsgSerial SentReply;    // A structure cointaning the 4 parts composing a message in char arrays for the QHive
        String Value;   // Value in a string version, not sure if it is necessary anymore (??)
        char ValueCharArray[10]; // As above...

        bool ESPNOWReiceved = false;    //  A flag signaling the reception of a message from a QBeeT
        bool Waiting4Reply = false;     // A flag signaling the waiting of a message from a QBeeT

        int QBT;    // Index of the addressed QBeeT (QBT)

        char MACAddress[32];    // Variable for converting local MAC Address from string to a char array... is it useful?
        bool SuccessESPNOW;     // Variable heralding a successful transmission of ESPNOW messages. 
                                // Not used intensively for now but necessary for future stability updates.

        uint8_t WBTMACAddr[6][6]; // The max number of peers supported in ESPNow are 6 and MAC adddress is composed by 6 char

        MSGStruct RemoteComm;
        ReplyESPNOW WBTReply;

        //JsonDocument ParsedMsg;
        esp_now_peer_info_t QBTInfo;

        /**
        * @brief Initializes the sent and received message to an empty one.
        *
        * This function takes RecvReply and SentReply (structures composed by four 32-char arrays), and initialize them to
        * empty array.
        *
        * @return No return value because it sets attributes in the class.
        *
        * @note It is recommended to call this function before of the communication to avoid overlap of sequential messages.
        */
        void InitParams(); 

        /**
        * @brief Receive and parse the serial message received by the QHive.
        *
        * This function takes the serial commands from the QHive and splice them from their initial and final marker ("<" and ">").
        *
        * @return True when a message is identified and spliced
        */
        bool RecvMsg();

        /**
        * @brief Verify that the header of the message is the expected one
        *
        * This function takes the header of a message (the first four character, e.g. "CM: ") and verify that it is right
        *
        * @return True when it matched and false when wrong
        * 
        * @note It is unused for the moment. Is it necessary for future implementations?
        */
        bool CheckMsg(char Param[]); // Take a message stored in receivedChars and figure out its integrity
        
        /**
        * @brief Removes the header of the message and leave only the related parameter
        *
        * This function removes the header of a message (the first four character, e.g. "CM: ") and leaves only the related parameter. 
        * Finally, it copies these parameters into the related RecvReply/SentReply variables
        *
        * @param Param[] it is a char array refering to the header of the parameter (e.g. "CM: ")
        * 
        * @return No returns
        * 
        */
        void ParseMsg(char Param[]); // Take a message stored in receivedChars and figure out its integrity. Then, it extracts its value.

        /**
        * @brief Retrieves the MAC Address of the QComb and transmit it back
        *
        * This function retrieves the MAC address of the QComb and transmit it back
        *
        * @return No return
        * 
        * @note To be improved... Very unoptimal type change. Also does the MAC address needs to be stored into a variable?
        */
        void IdentifyToHive();

        /**
        * @brief Registers and pairs a QBeeT
        *
        * This function registers a QBeeT in the MAC address registry and pairs the QComB with the related QBeeT
        *
        * @param QBTNum Registry index for the QBeeT
        * 
        * @param MACAddress MAC Address of the QBeeT to register
        * 
        * @return No returns
        * 
        */        
        void RegisterQBT(int QBTNum, const char* MACAddress);


        /**
        * @brief Placeholder for a serial disconnect function
        *
        * @return No returns
        *
        * @note For the moment it does nothing because disconnecting the device restart the QComB 
        */ 
        void Disconnect();

        /**
        * @brief Receives a message from serial, parses it and forwards it to a QBeeT
        *
        * This function empties the memory, receive, record and parse a new serial message and forward the message to a QBeeT via ESPNOW
        * 
        * @return No returns
        *
        */ 
        void ReceiveCommand();

        /**
        * @brief Forwards the command to the QBeeT
        *
        * This function forwards a command to a  QBeeT 
        * 
        * @param MACAddress MAC Address of the QBeeT to communiate with
        * 
        * @param RemoteComm Command to be transmitted to the QBeeT (in a MSGStructure)
        * 
        * @return No returns
        * 
        */        
        void ForwardCommand(uint8_t *MacAddress, MSGStruct RemoteComm);

        /**
        * @brief Send the reply of the QBeeT back to the Qhive
        *
        * This function Send the reply from the QBeeT back to the QHive
        * 
        * @param Command The command executed from the QBeeT
        * 
        * @param ValFl The float value that has been obtained by the QBeeT (Meaningful only if a float is expected)
        * 
        * @param ValFl The string value that has been obtained by the QBeeT (Meaningful only if a string is expected)
        * 
        * @return No returns
        * 
        */
        void SendReply(char * Command, char *ValFL, char *ValStr);

        /**
        * @brief It verifies the delivery of the ESPNOW message
        *          
        * It verifies the delivery of the ESPNOW message and flags an error message in case it failed
        * 
        * @param mac_addr Mac address of the QBeeT
        * 
        * @param status status structure from the ESPNOW communication
        * 
        * @return No returns
        * 
        */        
        void OnDataSentESPNOW(const uint8_t *mac_addr, esp_now_send_status_t status);

        /**
        * @brief It copies in the local memory the received message
        *          
        * It copies in the local memory the received message
        * 
        * @param MacAddress Mac address of the QBeeT
        * 
        * @param Message Message received by the QBeeT
        * 
        * @param Size Size of the message received
        * 
        * @return No returns
        * 
        */           
        void ReceiveCommandESPNOW(const uint8_t * MacAddress, const uint8_t *Message, int Size);

};

#endif
