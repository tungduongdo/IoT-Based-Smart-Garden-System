#define BLYNK_PRINT Serial
#define BLYNK_TEMPLATE_ID "TMPL6EebSC9MH"
#define BLYNK_TEMPLATE_NAME "Cuối Kỳ"
#define BLYNK_AUTH_TOKEN "pz69MpB4Ap2ejCnLWumrNhhhaRMsXnr3"

#include <ESP8266WiFi.h>
#include "secrets.h"
#include "ThingSpeak.h"
#include <espnow.h>
#include <BlynkSimpleEsp8266.h>
#include "DHTesp.h"
#ifdef ESP32
#pragma message(THIS EXAMPLE IS FOR ESP8266ONLY!)
#error Select ESP8266 board.
#endif
DHTesp dht;

typedef struct struct_message {
    char a[32];
    int b;
    float c;
    String d;
    bool e;
} struct_message;
struct_message myData;

int keyIndex = 0;
WiFiClient client;

char ssid[] = "TKVM-VLDT";
char pass[] = "vldte305@tkvm";

unsigned long myChannelNumber = SECRET_CH_ID;
const char * myWriteAPIKey = SECRET_WRITE_APIKEY;

//#include "DHTesp.h"
//#ifdef ESP32
//#pragma message(THIS EXAMPLE IS FOR ESP8266 ONLY!)
//#error Select ESP8266 board.
//#endif
//DHTesp dht;
#define POT A0
#define LED_XANH D0
#define LED_DO D1
#define LED_XANH1 D2
#define LED_DO1 D3
#define LED_XANH2 D4
#define LED_DO2 D5
#define Relayq D6
#define Relayb D8


void OnDataRecv(uint8_t * mac, uint8_t *incomingData, uint8_t len) {
  memcpy(&myData, incomingData, sizeof(myData));
  Serial.print("Bytes received: ");
  Serial.println(len);

  Serial.print("Char: ");
  Serial.println(myData.a);

  Serial.print("Int: ");
  Serial.println(myData.b);

  Serial.print("Float: ");
  Serial.println(myData.c);

  Serial.print("String: ");
  Serial.println(myData.d);
  
  Serial.print("Bool: ");
  Serial.println(myData.e);
  Serial.println();
}


void setup()
{
  Serial.begin(115200);
  while (!Serial) {
// wait for serial port to connect. Needed for Leonardo native USB portonly
}
  WiFi.mode(WIFI_STA);
  ThingSpeak.begin(client);
  if (esp_now_init() != 0) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  esp_now_set_self_role(ESP_NOW_ROLE_SLAVE);
  esp_now_register_recv_cb(OnDataRecv);
  
  pinMode(Relayq, OUTPUT);
  digitalWrite(Relayq, LOW);
  pinMode(Relayb, OUTPUT);
  digitalWrite(Relayb, LOW);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  dht.setup(D7, DHTesp::DHT22);
 
}
void loop()
{
  delay(dht.getMinimumSamplingPeriod());
  float humidity = dht.getHumidity();
  float temperature = dht.getTemperature();
  Serial.println("humidity:");
  Serial.println(humidity);
  Serial.println("temperature:");
  Serial.println(temperature);
  Blynk.virtualWrite(V0,temperature);
  Blynk.virtualWrite(V1,humidity);
    if(WiFi.status() != WL_CONNECTED)
    {
  Serial.print("Attempting to connect to SSID: ");
  Serial.println(SECRET_SSID);
    while(WiFi.status() != WL_CONNECTED){
  WiFi.begin(ssid, pass); // Connect to WPA/WPA2 network. Change this line if using open or WEP network
  Serial.print(".");
  delay(2000);
  }
    }

  float value=analogRead(POT);
  float soil_val=map(value,0,1023,100,04);
  Serial.println("Độ ẩm đất:");
  Serial.println(soil_val);
  Serial.println("%");
  Blynk.virtualWrite(V2,soil_val);
  Blynk.virtualWrite(V3,myData.b);

  ThingSpeak.setField(3, soil_val);
  ThingSpeak.setField(4, myData.b);
  ThingSpeak.setField(2, humidity);
  ThingSpeak.setField(1, temperature);
  ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
  
  //if(50< myData.b <200){
    //digitalWrite(LED_DO2,LOW);
    //digitalWrite(LED_XANH2,HIGH);
    if(temperature>35)
  {
   Serial.println("Nhiệt độ cao");
   digitalWrite(LED_DO,HIGH);
   digitalWrite(LED_XANH,LOW);
   digitalWrite(Relayq,HIGH);
   digitalWrite(Relayb,HIGH);
  }

  else
  {
    Serial.println("Nhiệt độ bình thường");
    digitalWrite(LED_DO,LOW);
    digitalWrite(LED_XANH,HIGH);
    digitalWrite(Relayq,LOW);
    digitalWrite(Relayb,LOW);
  } 
  if(soil_val<60)
  {
   Serial.println("Độ ẩm đất thấp");
   digitalWrite(LED_DO1,HIGH);
   digitalWrite(LED_XANH1,LOW);
   digitalWrite(Relayb,HIGH);
  }
  else
  {
   Serial.println("Độ ẩm đất bình thường");
   digitalWrite(LED_DO1,LOW);
   digitalWrite(LED_XANH1,HIGH);
   digitalWrite(Relayb,LOW);
  }
  //}
  //else{
   //digitalWrite(LED_DO2,HIGH);
   //digitalWrite(LED_XANH2,LOW);
   //digitalWrite(Relayq,LOW);
   //digitalWrite(Relayb,LOW);
   //}
  Blynk.run();
  delay(15000);
}


