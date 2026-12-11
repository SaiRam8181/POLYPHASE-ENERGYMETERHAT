#include <RAKModbusMaster.h>
#include <Arduino.h>

#define OTAA_PERIOD (30000)
// #define SLEEP_TIME 900
#define ID 03
#define DEVID "15A904"
/*************************************

   LoRaWAN band setting:
     RAK_REGION_EU433
     RAK_REGION_CN470
     RAK_REGION_RU864
     RAK_REGION_IN865
     RAK_REGION_EU868
     RAK_REGION_US915
     RAK_REGION_AU915
     RAK_REGION_KR920
     RAK_REGION_AS923

 *************************************/

double myFreq = 865000000;
uint16_t sf = 9, bw = 125, cr = 0, preamble = 8, txPower = 22;

/***
 *  This code shows LoRaWan protocol joining the network in OTAA mode, class C, region IN865.
 *  Device will send unconfirmed uplink every 10 seconds.
 *  reboots the RAK device if it fails to send uplink continusly three times.
 *  recives the downlink only after transmiting a uplink data from end device coz of class C (after transmitting data end device will be in continous listen mode).
 *  recives downlink whenever data is sent through lorawan gateway.
 code modified 
***/


/** Packet buffer for sending */
static char mainString[100] = {0}; // main string buffer to hold all the data
uint8_t packetIndex = 0;
ModbusMaster node;
int baud_rate = 9600;
#define TE PA1  // TE - PD2
int postTransmissionDelay = 550;
// Serial1 Serial1;

int readModbusData(uint8_t devID, uint8_t regType, int fromReg, int toReg);


void preTransmission() {
  Serial1.flush();
  digitalWrite(TE, HIGH);
}
void postTransmission() {
  delayMicroseconds(postTransmissionDelay);  // This is different for ESP8266 - for atmega this is 3 msec
  //delay(1);
  digitalWrite(TE, LOW);
}

void send_cb(void) {

  Serial.printf("P2P set continues tx mode %s\r\n",

                api.lora.precv(0) ? "Success" : "Fail");
}

void setup() {
  Serial.begin(115200, RAK_AT_MODE);
  delay(2000);
  pinMode(PA1, OUTPUT);
  digitalWrite(PA1, HIGH);

  Serial.println("RAKwireless LoRa P2P ");
  Serial.println("------------------------------------------------------");

  if (api.lora.nwm.get() != 0) {
    Serial.printf("Set Node device work mode %s\r\n",
                  api.lora.nwm.set() ? "Success" : "Fail");
    api.system.reboot();
  }
  Serial.println("P2P Start");
  Serial.printf("Set P2P mode frequency %3.3f: %s\r\n", (myFreq / 1e6), api.lora.pfreq.set(myFreq) ? "Success" : "Fail");
  Serial.printf("Set P2P mode spreading factor %d: %s\r\n", sf, api.lora.psf.set(sf) ? "Success" : "Fail");
  Serial.printf("Set P2P mode bandwidth %d: %s\r\n", bw,api.lora.pbw.set(bw) ? "Success" : "Fail");
  Serial.printf("Set P2P mode code rate 4/%d: %s\r\n", (cr + 5), api.lora.pcr.set(cr) ? "Success" : "Fail");
  Serial.printf("Set P2P mode preamble length %d: %s\r\n", preamble, api.lora.ppl.set(preamble) ? "Success" : "Fail");
  Serial.printf("Set P2P mode tx power %d: %s\r\n", txPower, api.lora.ptp.set(txPower) ? "Success" : "Fail");

  api.lora.registerPSendCallback(send_cb);
  Serial1.begin(baud_rate);
  //   if (api.system.sleep.registerWakeupCallback(WakeupCallback) == false) {
  //   Serial.println("Create Wakeup Callback failed.");
  // }
  
  delay(5000);
}

void uplink_routine_confirmed() {
  // packetIndex;
  uint8_t length=strlen(mainString);
  Serial.println("mainString_uplink:"+String(mainString));
  Serial.print("mainstring_length:"+String(length));

  if (api.lora.psend(length, (uint8_t *)mainString)) //changed 1=>3 
  {
    Serial.println("Sending is requested");
  } else {
    Serial.println("Sending failed");
  }
  delay(100);
}

uint64_t last = 0;
// uint64_t elapsed;
void loop() {
  // while(1){
  if ((millis() - last) > OTAA_PERIOD) {

    packetIndex = 0;
    //read packet1
    // int status = readModbusData(1,3,0,50);
    int status = readModbusData(1, 3, 2, 8);
    mainString[packetIndex++] = 1;
    packetIndex++;
    if (status == 1) 
    {
      Serial.println("modbus data recived");
      int i = 0;
      while (i < 6) 
      {
        prepareUpload(i);
        i += 2;
      }
      delay(1000);
    } else
      Serial.println("modbus error packet1");
    mainString[1] = packetIndex;
    uplink_routine_confirmed();
    delay(OTAA_PERIOD);
    packetIndex = 0;
    mainString[packetIndex++] = 2;
    packetIndex++;


    /* read packet2 */
    status = readModbusData(1, 3, 8, 14);
    if (status == 1) 
    {
      Serial.println("modbus data recived");
      int i = 0;
      while (i < 6) 
      {
        prepareUpload(i);
        i += 2;
      }
      delay(1000);
    } else
      Serial.println("modbus error packet2 ");
    mainString[1] = packetIndex;
    uplink_routine_confirmed();
    delay(OTAA_PERIOD);
    packetIndex = 0;
    mainString[packetIndex++] = 3;
    packetIndex++;

    /* read packet3 */
    status = readModbusData(1, 3, 14, 20);
    if (status == 1) 
    {
      Serial.println("modbus data recived");
      int i = 0;
      while (i < 12) {
        prepareUpload(i);
        i += 2;
      }
      delay(1000);
    } else
      Serial.println("modbus error packet3");
    delay(1000);


    /* read packet3 volt */
    status = readModbusData(1, 3, 0, 2);
    if (status == 1)
     {
      Serial.println("modbus data recived");
      int i = 0;
      while (i < 2) 
      {
        prepareUpload(i);
        i += 2;
      }
      delay(1000);
    } else
      Serial.println("modbus error  packet3 vol");

    mainString[1] = packetIndex;
    uplink_routine_confirmed();
    delay(OTAA_PERIOD);
    last = millis();
  }

  // api.system.sleep.all(SLEEP_TIME*1000);

  //  api.system.sleep.all(OTAA_PERIOD);
}



int readModbusData(uint8_t devID, uint8_t regType, int fromReg, int toReg)
 {
  int result;
  int regAd = fromReg;
  int len = toReg - fromReg;


  if (len > 125)  // modbus master library cannot read more than 125 registers at once.
    return -1;
  // INFO("Getting reading from reg: ");INFOLN(fromReg);
  // INFO("reading a length of:");INFOLN(len);
  node.begin(devID, Serial1);

  node.preTransmission(preTransmission);    // change to delayRes
  node.postTransmission(postTransmission);  // change to delayRes

  // if(regType == INPUT_REGISTER) // input registers
  //   result = node.readInputRegisters(regAd,len);
  // else if(regType == HOLDING_REGISTER) // holding registers
  result = node.readHoldingRegisters(regAd, len);

  delay(500);

  if (result == node.ku8MBSuccess)
  {
    return 1;
  } else
    return 0;
}

void prepareUpload(int index) 
{
  int reg0, reg1;
  reg0 = node.getResponseBuffer(index);
  index++;
  reg1 = node.getResponseBuffer(index);

  char dataString[50];
  sprintf(dataString, "%02x%02x%02x%02x", reg0 >> 8, reg0 & 0xFF, reg1 >> 8, reg1 & 0xFF);
  // Serial.println();
  // snprintf(mainString, sizeof(mainString), "%,%02d,%s,", ID, DEVID);
  strcat(mainString, dataString);
  Serial.println("mainString_contains:"+String(mainString));

} 