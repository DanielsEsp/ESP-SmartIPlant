



//        Bot name : EspSmartIPlant
//        User name: espsmartplant_bot à utiliser pour premier accès
//        IDBot    : 1406207106
//        API token: 8768236357:AAErujIVHDTdBwGHcT0utvI-D1MuDVlZT6o
//                   

       
#include <WiFi.h>
#include <WiFiClientSecure.h>
          const char* ssid = "Bbox-E295749E-2,4GHz";
          const char* password = "Mb&2427242711";
#include <UniversalTelegramBot.h> 
#define   BOTtoken "8768236357:AAErujIVHDTdBwGHcT0utvI-D1MuDVlZT6o"
#define   CHAT_ID "1406207106"
          WiFiClientSecure client;
          UniversalTelegramBot bot(BOTtoken, client);
          int botRequestDelay = 5000;
          unsigned long lastTimeBotRan;

#include <Wire.h>
#include <U8g2lib.h>
          U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);
//        U8G2_R0 ou U8G2_R2: mode paysage, U8G2_R1 ou U8G2_R3: mode portrait

#define photoTrygger  33
#define sensorReserve 34
#define sensorPlante  35
#define pump   32 
    int niveau;
//    int lecture;
    int pourcent;
    int secheresse;
    int secheresseIndex = 2000;
   bool autoFlag = 0;
   bool autoPump = 0;
   bool pumpOnFlag  = 0;
   bool pumpOffFlag = 0;
 
#define autoTouch 25
#define offTouch  26
#define pumpTouch 27

#include <ArduinoJson.h>


int niveauPourcent(int lecture) {
  
    if (lecture >= 1910) return 0;
    if (lecture <= 1112) return 100;

    if (lecture > 1318)
        return map(lecture, 1910, 1318, 0, 25);

    if (lecture > 1176)
        return map(lecture, 1318, 1176, 25, 50);

    if (lecture > 1145)
        return map(lecture, 1176, 1145, 50, 75);

    return map(lecture, 1145, 1112, 75, 100);
    
}


void handleNewMessages(int numNewMessages) {

     Serial.println("handleNewMessages");
     Serial.println(String(numNewMessages));

     for (int i=0; i<numNewMessages; i++) {
          // Chat id of the requester
          String chat_id = String(bot.messages[i].chat_id);
          if (chat_id != CHAT_ID) {
              bot.sendMessage(chat_id, "Unauthorized user", "");
              continue;
             }
    
           // Print the received message
           String text = bot.messages[i].text;
           Serial.println(text);
           String from_name = bot.messages[i].from_name;

           if (text == "/Mode_AUTO") {
               text = "";
               autoFlag = 1;
               bot.sendMessage(chat_id, "Mode auto engagé");
               bot.sendMessage(chat_id, "Niveau réserve " + String(niveau) + " %");
               Serial.println("Mode auto engagé");
               Serial.print("Niveau réserve "); Serial.print(niveau); Serial.println(" %");

               u8g2.drawFrame(0, 50, 40, 14);
               u8g2.setDrawColor(1);
               u8g2.drawBox(1, 51, 38, 12);
               u8g2.setDrawColor(2);
               u8g2.setCursor(3, 60);
               u8g2.print("Auto ON");
               u8g2.setDrawColor(1);

               u8g2.drawFrame(42, 50, 40, 14);
               u8g2.setDrawColor(0);
               u8g2.drawBox(43, 51, 41, 12);
               u8g2.setDrawColor(2);
               u8g2.setCursor(45, 60);
               u8g2.print("Auto OFF");
               u8g2.setDrawColor(1);
               u8g2.sendBuffer();
              }

           if (text == "/Auto_OFF") {
               text = "";
               autoFlag = 0;
               bot.sendMessage(chat_id, "Mode auto OFF");
               bot.sendMessage(chat_id, "Niveau réserve " + String(niveau) + " %");
               Serial.println("Mode auto OFF");
               Serial.print("Niveau réserve "); Serial.print(niveau); Serial.println(" %");

               u8g2.drawFrame(0, 50, 40, 14);
               u8g2.setDrawColor(0);
               u8g2.drawBox(1, 51, 38, 12);
               u8g2.setDrawColor(2);
               u8g2.setCursor(3, 60);
               u8g2.print("Auto ON");
               u8g2.setDrawColor(1);

               u8g2.drawFrame(42, 50, 43, 14);
               u8g2.setDrawColor(1);
               u8g2.drawBox(43, 51, 42, 12);
               u8g2.setDrawColor(2);
               u8g2.setCursor(45, 60);
               u8g2.print("Auto OFF");
               u8g2.setDrawColor(1);
               u8g2.sendBuffer();
              }

           if (text == "/Photo") {
               text = "";
               bot.sendMessage(chat_id, "Photo en traitement, ...");
               digitalWrite(photoTrygger, HIGH);
               delay(100);
               digitalWrite(photoTrygger, LOW);
               bot.sendMessage(chat_id, "Envoi en cours, ...");            
              }

         }

}



void setup() {

     Serial.begin(115200); Serial.println();

     WiFi.mode(WIFI_STA);
     WiFi.begin(ssid, password);
     while (WiFi.status() != WL_CONNECTED) {
            delay(1000);
            Serial.println("Connecting to WiFi..");
           }
     Serial.println(WiFi.localIP());

     pinMode(autoTouch, INPUT_PULLDOWN);          
     pinMode(offTouch, INPUT_PULLDOWN);
     pinMode(pumpTouch, INPUT_PULLDOWN);
     pinMode(pump, OUTPUT); digitalWrite(pump, LOW);
     pinMode(photoTrygger, OUTPUT); digitalWrite(photoTrygger, LOW);
     
     u8g2.begin();
     u8g2.enableUTF8Print();
     u8g2.setFontMode(1);
     u8g2.clearBuffer();
     u8g2.setFont(u8g2_font_profont12_tf);// 10-12
     u8g2.setCursor(20, 30);
     u8g2.print("Initialisation");
     u8g2.sendBuffer();
     
     client.setCACert(TELEGRAM_CERTIFICATE_ROOT);
               String welcome  = "\n\nEspSmartIPlant\t";
                      welcome += "   Télégram Bot\n";
                      welcome += "-------------------------------\n";
               String keyboardJson = "[[\"/Mode_AUTO\", \"/Auto_OFF\", \"/Photo\"]]";
               bot.sendMessageWithReplyKeyboard(CHAT_ID, "Bonjour,\nbienvenue à", "", keyboardJson, true);
               bot.sendMessage(CHAT_ID, welcome, "");

     long somme = 0;
     for (int i = 0; i < 10; i++) {
          somme += analogRead(sensorReserve);
         }
     int sensorValue = somme / 10;
     niveau = constrain(map(sensorValue, 1000, 1400, 100, 0), 0, 100);
     int largeurBargraph = map(niveau, 0, 100, 0, 108);
     
     u8g2.clearBuffer();
     u8g2.setCursor(30, 10);
     u8g2.print("Réserve "); u8g2.print(niveau); u8g2.print(" %");
     u8g2.drawFrame(10, 15, 110, 10);
     u8g2.drawBox(11, 16, largeurBargraph, 8);

     u8g2.setFont(u8g2_font_profont10_tf);         
     u8g2.drawFrame(0, 50, 40, 14);
     u8g2.setCursor(3, 60);
     u8g2.print("Auto ON");

     u8g2.setDrawColor(1);
     u8g2.drawFrame(42, 50, 43, 14);
     u8g2.setDrawColor(1);
     u8g2.drawBox(43, 51, 42, 12);
     u8g2.setDrawColor(2);
     u8g2.setCursor(45, 60);
     u8g2.print("Auto OFF");
     u8g2.setDrawColor(1);
     
     u8g2.drawFrame(88, 50, 40, 14);
     u8g2.setCursor(91, 60);
     u8g2.print("Arroser"); 

     u8g2.sendBuffer(); 
                        
}


void loop() {

     if ( WiFi.status() != WL_CONNECTED ) {
        ESP.restart(); delay(50);
        }


     long somme = 0;
     for (int i = 0; i < 10; i++) {
          somme += analogRead(sensorReserve);
         }
     int sensorValue = somme / 10;
     niveau = constrain(map(sensorValue, 1000, 1400, 100, 0), 0, 100);
     int largeurBargraph = map(niveau, 0, 100, 0, 108);

     u8g2.setDrawColor(0);
     u8g2.drawBox(0, 0, 128, 30);
     u8g2.setDrawColor(1);     
     u8g2.setCursor(30, 10);
     u8g2.print("Réserve "); u8g2.print(niveau); u8g2.print(" %");
     u8g2.drawFrame(10, 15, 110, 10);
     u8g2.drawBox(11, 16, largeurBargraph, 8);
     u8g2.sendBuffer();

     if (millis() > lastTimeBotRan + botRequestDelay)  {
         int numNewMessages = bot.getUpdates(bot.last_message_received + 1);
         while (numNewMessages) {
                Serial.println("got response");
                handleNewMessages(numNewMessages);
                numNewMessages = bot.getUpdates(bot.last_message_received + 1);
               }
         lastTimeBotRan = millis();
        }

     if (digitalRead(autoTouch) == HIGH) { 
         autoFlag = 1;
         pumpOnFlag = 0;
         Serial.println("Auto ON");

         u8g2.drawFrame(0, 50, 40, 14);
         u8g2.setDrawColor(1);
         u8g2.drawBox(1, 51, 38, 12);
         u8g2.setDrawColor(2);
         u8g2.setCursor(3, 60);
         u8g2.print("Auto ON");
         u8g2.setDrawColor(1);

         u8g2.drawFrame(42, 50, 40, 14);
         u8g2.setDrawColor(0);
         u8g2.drawBox(43, 51, 41, 12);
         u8g2.setDrawColor(2);
         u8g2.setCursor(45, 60);
         u8g2.print("Auto OFF");
         u8g2.setDrawColor(1);
         u8g2.sendBuffer();

         bot.sendMessage(CHAT_ID, "Mode auto engagé");
         bot.sendMessage(CHAT_ID, "Niveau réserve " + String(niveau) + " %");
        
        }

     if (digitalRead(offTouch) == HIGH) { 
         autoFlag = 0;
         Serial.println("Auto OFF"); 

         u8g2.drawFrame(0, 50, 40, 14);
         u8g2.setDrawColor(0);
         u8g2.drawBox(1, 51, 38, 12);
         u8g2.setDrawColor(2);
         u8g2.setCursor(3, 60);
         u8g2.print("Auto ON");
         u8g2.setDrawColor(1);

         u8g2.drawFrame(42, 50, 43, 14);
         u8g2.setDrawColor(1);
         u8g2.drawBox(43, 51, 42, 12);
         u8g2.setDrawColor(2);
         u8g2.setCursor(45, 60);
         u8g2.print("Auto OFF");
         u8g2.setDrawColor(1);
         u8g2.sendBuffer();        

         bot.sendMessage(CHAT_ID, "Mode auto OFF");
         bot.sendMessage(CHAT_ID, "Niveau réserve " + String(niveau) + " %");
        
        } 

     if (digitalRead(pumpTouch) == HIGH) { 

         if (autoFlag == 1) {
             autoFlag = 0;
             Serial.println("Sortie du mode AUTO");
             u8g2.drawFrame(0, 50, 40, 14);
             u8g2.setDrawColor(0);
             u8g2.drawBox(1, 51, 38, 12);
             u8g2.setDrawColor(2);
             u8g2.setCursor(3, 60);
             u8g2.print("Auto ON");
             u8g2.setDrawColor(1);

             u8g2.drawFrame(42, 50, 43, 14);
             u8g2.setDrawColor(1);
             u8g2.drawBox(43, 51, 42, 12);
             u8g2.setDrawColor(2);
             u8g2.setCursor(45, 60);
             u8g2.print("Auto OFF");
             u8g2.setDrawColor(1);
             u8g2.sendBuffer();        
             bot.sendMessage(CHAT_ID, "Sortie du mode AUTO");
             bot.sendMessage(CHAT_ID, "par arrosage MANUEL");
            }

         Serial.println("Pumping");
         digitalWrite(pump, HIGH);         
         // Affichage inverse
         u8g2.drawFrame(88, 50, 40, 14);
         u8g2.setDrawColor(1);
         u8g2.drawBox(89, 51, 38, 12);
         u8g2.setDrawColor(0);
         u8g2.setCursor(91, 60);
         u8g2.print("Arroser");
         u8g2.setDrawColor(1);
         u8g2.sendBuffer(); 
         
        } else {
         if (autoFlag == 0) {         
             digitalWrite(pump, LOW);
             // Affichage normal
             u8g2.drawFrame(88, 50, 40, 14);
             u8g2.setDrawColor(0);
             u8g2.drawBox(89, 51, 38, 12); 
             u8g2.setDrawColor(1);
             u8g2.setCursor(91, 60);
             u8g2.print("Arroser");
             u8g2.sendBuffer();          
            }
        }

     if (autoFlag == 1) {
         secheresse = analogRead(sensorPlante);
         Serial.print("Sécheresse "); Serial.println(secheresse);
         if (secheresse > secheresseIndex) {
             autoPump = 1;

             long somme = 0;
             for (int i = 0; i < 10; i++) {
                  somme += analogRead(sensorReserve);
                 }
             int sensorValue = somme / 10;
             niveau = constrain(map(sensorValue, 1000, 1400, 100, 0), 0, 100);

             if (pumpOnFlag == 0) {
                 pumpOnFlag = 1;
                 pumpOffFlag = 0;
                 bot.sendMessage(CHAT_ID, "Arrosage par mode AUTO");    
                 bot.sendMessage(CHAT_ID, "Niveau réserve " + String(niveau) + " %");
                }
             digitalWrite(pump, HIGH);

            } else {
              autoPump = 0;
              pumpOnFlag = 0;

              long somme = 0;
              for (int i = 0; i < 10; i++) {
                   somme += analogRead(sensorReserve);
                  }
              int sensorValue = somme / 10;
              niveau = constrain(map(sensorValue, 1000, 1400, 100, 0), 0, 100); //  HI-LO

             if (pumpOffFlag == 0) { 
                 bot.sendMessage(CHAT_ID, "Fin d'arrosage AUTO"); 
                 bot.sendMessage(CHAT_ID, "Niveau réserve " + String(niveau) + " %");
                }
             pumpOnFlag = 0;
             pumpOffFlag = 1;
             digitalWrite(pump, LOW);
            }
        }


//      FAIRE INDICATEUR DE SECHERESSE
//        AVEC ETALONNAGE PREALABLE

}


//
