#include "CommManager.hpp"

void CommManager::ReceiveCommandESPNOW(const uint8_t * MacAddress, const uint8_t *Message, int Size) {
    memcpy(&WBTReply, Message, sizeof(WBTReply));
    ESPNOWReiceved = true;
}

bool CommManager::RecvMsg() {
  while (NewMsg == false) {
    if(Serial.available() > 0) { 
    ch = Serial.read();

    if (RecvOn == true) {
      if (ch == endMarker) {
        receivedChars[index] = '\0'; // terminate the string
        RecvOn = false;
        index = 0;
        NewMsg = true;
        break;
      } 
      else if (ch != endMarker) {
        receivedChars[index] = ch;
        index++;
      }
    }
    if (ch == startMarker) {
      RecvOn = true;
    }

  }
}
  return true;
}

bool CommManager::CheckMsg(char Param[]) {
  for(int i = 0; i<=4; i++) {
    if (Param[i] != receivedChars [i]) {return false;}
  }
  return true;
}

void CommManager::InitParams(){
  for(int i = 0; i<=32; i++) {
    RecvReply.CM[i] = 0;
    RecvReply.DV[i] = 0;
    RecvReply.VF[i] = 0;
    RecvReply.VS[i] = 0;
    SentReply.CM[i] = 0;
    SentReply.DV[i] = 0;
    SentReply.VF[i] = 0;
    SentReply.VS[i] = 0;
  }
}

void CommManager::ParseMsg(char Param[]) {
  char receivedArgs[32];
  for(int i = 4; i<=32; i++) {
    receivedArgs[i-4] = receivedChars [i];

  }

  if(strcmp(Param, "CM: ")== 0) {
    strcpy(RecvReply.CM, receivedArgs);
    strcpy(SentReply.CM, receivedArgs);

  }
  else if(strcmp(Param, "DV: ")== 0) {
    strcpy(RecvReply.DV, receivedArgs);
    strcpy(SentReply.DV, receivedArgs);
  }
  else if(strcmp(Param, "VF: ")== 0) {strcpy(RecvReply.VF, receivedArgs);}
  else if(strcmp(Param, "VS: ")== 0) {strcpy(RecvReply.VS, receivedArgs);}
}

void CommManager::ReceiveCommand() {
  InitParams();
  integrity [0] = RecvMsg();
  ParseMsg("CM: ");
  NewMsg = false;
  
  integrity [1] = RecvMsg();
  ParseMsg("DV: ");
  NewMsg = false;
  
  integrity [2] = RecvMsg();
  ParseMsg("VF: ");
  NewMsg = false;
  
  integrity [3] = RecvMsg();
  ParseMsg("VS: ");
  NewMsg = false;
  
  if (strcmp(RecvReply.CM, "Identify") == 0) {
      IdentifyToHive();
      SendReply(SentReply.CM, SentReply.VF, SentReply.VS);
      return;
    }
  else if (strcmp(RecvReply.CM, "RegQBT") == 0) {
      QBT = atoi(RecvReply.VF);
      const char* tempMAC = RecvReply.VS;
      RegisterQBT(QBT, tempMAC);
      Waiting4Reply = true;
      return;
    }
  else {

    strcpy(RemoteComm.Command, RecvReply.CM);
    RemoteComm.Value = atof(RecvReply.VF);
    ForwardCommand(WBTMACAddr[atoi(RecvReply.DV)], RemoteComm);
    Waiting4Reply = true;
    return;
    } 
}

void CommManager::IdentifyToHive() {
  {String MACAdd;
  MACAdd = WiFi.macAddress();
  MACAdd.toCharArray(MACAddress, 32);}
  strcpy(SentReply.VF, "0");
  strcpy(SentReply.VS, MACAddress);
}

void CommManager::RegisterQBT(int QBTNum, const char* MACAddr) {
  sscanf(MACAddr,"%2x:%2x:%2x:%2x:%2x:%2x", &WBTMACAddr[QBTNum][0], &WBTMACAddr[QBTNum][1], 
    &WBTMACAddr[QBTNum][2], &WBTMACAddr[QBTNum][3], &WBTMACAddr[QBTNum][4], &WBTMACAddr[QBTNum][5]);  
  memcpy(QBTInfo.peer_addr, WBTMACAddr[QBTNum], 6);
  QBTInfo.channel = 0;  
  QBTInfo.encrypt = false;

  if (esp_now_add_peer(&QBTInfo) != ESP_OK) {Value = "0";}
  else {
    strcpy(RemoteComm.Command, "RegQBT");
    RemoteComm.Value = 1.0;
    ForwardCommand(WBTMACAddr[QBTNum], RemoteComm);
    Value = "1.0";
  }
}

void CommManager::Disconnect() {}

void CommManager::OnDataSentESPNOW(const uint8_t *mac_addr, esp_now_send_status_t status) {
  status = ESP_NOW_SEND_SUCCESS;
  if (status == 0){
    SuccessESPNOW = true;
  }
  else{
    SuccessESPNOW = false;
    SendReply(SentReply.CM, "0.0", "Err05");
  }
}


void CommManager::ForwardCommand(uint8_t *MacAddress, MSGStruct Comm) {
  esp_err_t result = esp_now_send(MacAddress, (uint8_t *) &Comm, sizeof(Comm));
}

void CommManager::SendReply(char * Command, char * ValFl, char * ValStr) {
  while(Serial.availableForWrite()<100) {Serial.read();}
  
  Serial.print("{'CM': '");
  Serial.print(Command);
  Serial.print("'}");

  Serial.print("{'VF': ");
  Serial.print(ValFl);
  Serial.print("}");
  
  Serial.print("{'VS': '");
  Serial.print(ValStr);
  Serial.print("'}");
}
