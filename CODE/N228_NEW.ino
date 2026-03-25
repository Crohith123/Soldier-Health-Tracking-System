#include <SoftwareSerial.h>
#include <TinyGPS++.h>
#include <Wire.h>
#include <LiquidCrystal.h>
LiquidCrystal lcd(11, 12, A0, A1, A2, 13);  // set the LCD address to 0x27 for a 16 chars and 2 line display
TinyGPSPlus gps;
SoftwareSerial gsm(A5, A4);
SoftwareSerial ss(8, 10);
// Variables and Macros
/**************** 4G GSM Variables ****************/
#define OK "OK"
#define AT "AT"

#define config_sms  "This number is configured."
#define user_cut_call  "USER cut the call"
#define USER_not_Answering  "USER not Answering call..."
#define call_establish  "call establish.."
#define disconnecting_call  "disconnecting call"
#define cant_make_CALL  "can't make CALL"
#define  ERROR_str "ERROR"

String gsm_response = "";
String phone_number = "";

unsigned long current_time = 0;
/**************************************************/

String lat = "";
String lon = "";
String msg = "";

String site = "\nhttp://maps.google.com/maps?f=q&q=";
String help1 = "Soldier need help\n";

String send_data_string;
String alert = "1";
String call_data = "";
const int buzzer = 9;
const int tempPin = A3;
const int HR_RX = 4;
const int HELP = 7;
const int entr = 2;
const int bck = 3;
const int up = 5;
const int dwn = 6;   // the number of the pushbutton pin
const int gsm_power = 1;

float tempC;
unsigned int reading;

long time1;
long time2;
int beats, last_rate;
int smssend = 0;
unsigned int oldSample, sample;
int count = 0;
int x = 30;
int y = 120;
unsigned long pulse;
unsigned int i = 1;
long measurementStartTime = 0;
int e_chk1 = 0;
int e_chk2 = 0;
int menu = 1;
int menu_sel = 1;
int distress = 0;
int ret = 0;
unsigned long lasttime = 0;
unsigned long interval = 60000;
unsigned long currenttime = 0;

void setup()
{
  Serial.begin(9600);

  lcd.begin(16, 2);                     // initialize the lcd
  delay(1000);
  //  lcd.backlight();
  pinMode(HR_RX, INPUT);  //Signal pin to input
  pinMode(entr, INPUT_PULLUP);
  pinMode(bck, INPUT_PULLUP);
  pinMode(up, INPUT_PULLUP);
  pinMode(dwn, INPUT_PULLUP);
  pinMode(HELP, INPUT_PULLUP);
  pinMode(buzzer, OUTPUT);
  pinMode(tempPin, INPUT);
  digitalWrite(buzzer, LOW);
  delay(500);
  digitalWrite(buzzer, HIGH);
  delay(500);
  digitalWrite(buzzer, LOW);
  delay(1000);

  main_display();
  delay(2000);

  Serial.println(F("Please wait for 20 seconds.."));
  Serial.println(F("GSM Initializing.."));

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(F("Connecting GSM..."));

  /* Initializing GSM...
     Don't worry about baudrate, below function will handle everything
     Just wait for 20 seconds atleast to Initialize GSM */
  initializeGSM();// initiallizing the gsm

  // ==========================================================================
  // Below code just checks whether GSM is now in working condition or not
  Serial.println(F("Waiting for GSM to response"));
  while (!getResponse(AT, OK, 5000))
  {
    /* Write your LCD Code here to 'Press Reset'
       if GSM is not working. */
    delay(200);
  }
  Serial.println(F("GSM is ready now!"));
  // ==========================================================================

  /* Below function will test the GSM Module with all the required AT commands
     and there responses in order to check our GSM Module is fully functional
     or not. */
  if (connectGSM())// connecting the gsm
  {
    Serial.println(F("GSM Connected!"));
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(F("GSM Connected!"));
    delay(2000);
  }

  /* To Register your number send SMS of your number in below format:
      +91XXXXXXXXXX#
     Please use '*' in the start of your number and '#' at the end */
  Serial.println(F("Waiting for SMS.."));
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(F("Waiting for User"));
  lcd.setCursor(0, 1);
  lcd.print(F("to SMS.."));
  if (registerNumber())// tegistering the number
  {
    Serial.print(F("User number: "));
    Serial.println(phone_number);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(phone_number);
    lcd.setCursor(0, 1);
    lcd.print(F("Registered."));
    sendSMS(phone_number, F("Your number is Registered."));
  }

}

void loop()
{
  while (1)
  {
    while (menu == 1)
    {
      if (menu_sel == 1)
      {
        lcd.clear();
        lcd.print(F("->>1.Start"));
        lcd.setCursor(0, 1);
        lcd.print(F("   2.Setting"));
      }
      else if (menu_sel == 2)
      {
        lcd.clear();
        lcd.print(F("   1.Start"));
        lcd.setCursor(0, 1);
        lcd.print(F("->>2.Setting"));
      }
      if (digitalRead(entr) == LOW)
        menu = 0;
      else if (digitalRead(up) == 0)
        menu_sel = 1;
      else if (digitalRead(dwn) == 0)
        menu_sel = 2;

      e_chk1 = 0;
      e_chk2 = 0;
      delay(500);
    }
    if (menu_sel == 1)
    {
      lcd.clear();
      lcd.print(F("Initiallizing......."));
      delay(500);
      lasttime = millis();
      while (digitalRead(bck) == HIGH)
      {
        currenttime = millis();
        if ((currenttime - lasttime) >= interval)
        {
          lasttime = currenttime;
          alert = "1";
          gps_track(0);
        }
        lcd.clear();
        lcd.print(F("Beats/minute:"));
        lcd.print(beats);
        lcd.setCursor(0, 1);
        lcd.print(F("Temp:"));
        lcd.print(tempC);
        lcd.print(F("\337C"));
        hbt();
        if (digitalRead(HELP) == LOW)
        {
          distress = 1;
          break;
        }
      }
      menu = 1;
      menu_sel = 1;
      delay(500);
    }

    if (menu_sel == 2 && distress == 0)
    {
      lcd.clear();
      lcd.print(F("Set lower limit"));
      lcd.setCursor(8, 1);
      lcd.print(x);
      delay(1000);
      while (digitalRead(entr) == HIGH)
      {
        lcd.setCursor(8, 1);
        lcd.print(x);
        if (digitalRead(up) == LOW)
        {
          x = x + 10;
          if (x > 70)
          {
            x = 30;
          }
          delay(200);
        }
        else if (digitalRead(dwn) == LOW)
        {
          x = x - 10;
          if (x < 30)
          {
            x = 70;
          }
          delay(200);
        }
      }
      delay(500);

      lcd.clear();
      lcd.print(F("Set higher limit"));
      lcd.setCursor(8, 1);
      lcd.print(y);
      lcd.print("  ");
      while (digitalRead(entr) == HIGH)
      {
        lcd.setCursor(8, 1);
        lcd.print(y);
        lcd.print("  ");
        if (digitalRead(up) == LOW)
        {
          y = y + 10;
          if (y > 200)
          {
            y = 70;
          }
          delay(500);
        }
        else if (digitalRead(dwn) == LOW)
        {
          y = y - 10;
          if (y < 70)
          {
            y = 200;
          }
          delay(500);
        }
      }
      delay(500);
      menu = 1;
    }

    if (distress == 1 || digitalRead(HELP) == LOW)
    {
      lcd.clear();
      lcd.print(F(" Soldier "));
      lcd.setCursor(0, 1);
      lcd.print(" Need Help");
      tone(buzzer, 50, 3000);
      alert = "2";
      hbt();
      gps_track(1);
      tone(buzzer, 50, 3000);
      while (digitalRead(bck) == HIGH);
      menu = 1;
      distress = 0;
      while (digitalRead(bck) == HIGH);
    }
  }
}

void hbt()//Function to check the beats// calculating the heartbeat and tempreture
{
  int k = 0;
  long t_out1 = millis();
  bool zero = false;
  while (k < 10)
  {
    if (digitalRead(HR_RX))
    {
      t_out1 = millis();
      if (k == 0)
        time1 = millis();
      k++;
      while (digitalRead(HR_RX));
    }
    if (millis() - t_out1 > 2000)
    {
      zero = true;
      break;
    }
  }
  if (!zero)
  {
    time2 = millis();
    beats = time2 - time1;
    beats = beats / 10;
    beats = 60000 / beats;
    if (beats >= 200)
    {
      beats = last_rate;
    }
  }
  else
  {
    k = 0;
    beats = 0;
  }
  lcd.clear();
  lcd.print(F("Beats/minute:"));
  lcd.print(beats);
  lcd.print("   ");
  last_rate = beats;
  k = 0;
  temp();
}

float temp()//Function to check the tempreature
{

  reading = analogRead(tempPin);
  float mv = (reading / 1024.0) * 500;
  float cel = mv / 12;
  tempC = cel;
  lcd.setCursor(0, 1);
  lcd.print(F("Temp:"));
  lcd.print(tempC);
  lcd.print("\337C");
  delay(10);
}


void main_display()//Function for the lcd
{
  lcd.clear();
  lcd.print(F("Soldier Tracking "));
  lcd.setCursor(0, 1);
  lcd.print(F("     SYSTEM     "));
  delay(2000);
}
void gps_track(int mode)// Function to the track the gps location
{
  if (!connectGPS()) // connecting with gps
  {
    Serial.println(F("GPS out of range!"));
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(F("GPS out of range :("));
    if (mode == 0)
    {
      msg = "HR=" + String (beats) + "\nTemp=" + String (tempC) + "\ngps not working..";
    }
    else if (mode == 1)
    {
      msg = help1 + "gps not working..";
    }
  }

  else
  {
    lcd.clear();
    lcd.print("LAT=");
    lcd.print(lat);
    lcd.setCursor(0, 1);
    lcd.print("LON=");
    lcd.print(lon);
    if (mode == 0)
    {
      msg = "HR=" + String (beats) + "\nTemp=" + String (tempC) + site + lat + "," + lon + "&z=16";
    }
    else if (mode == 1)
    {
      msg = help1 + site + lat + "," + lon + "&z=16";
    }
  }
  delay(1000);
  gsm.listen();
  sendSMS(phone_number, msg);
  gsm.end();
  delay(1000);
}

bool connectGPS() // function to Connect the gps
{
  ss.begin(9600);

  Serial.print("Simple TinyGPS library v. ");
  Serial.println(TinyGPSPlus::libraryVersion());
  Serial.println("by Mikal Hart");
  Serial.println();
  float flat, flon;
  bool newData = false;
  // For one second we parse GPS data and report some key values
  for (unsigned long start = millis(); millis() - start < 1000;)
  {
    while (ss.available() > 0)
    {
      if (gps.encode(ss.read()))
        newData = true;
    }
  }

  if (newData)
  {
    //    gps.f_get_position(&flat, &flon, &age);
    //    Serial.print("LAT=");
    //    Serial.print(flat == TinyGPS::GPS_INVALID_F_ANGLE ? 0.0 : flat, 6);
    //    Serial.print(" LON=");
    //    Serial.print(flon == TinyGPS::GPS_INVALID_F_ANGLE ? 0.0 : flon, 6);
    //    Serial.print(" SAT=");
    //    Serial.print(gps.satellites() == TinyGPS::GPS_INVALID_SATELLITES ? 0 : gps.satellites());
    //    Serial.print(" PREC=");
    //    Serial.print(gps.hdop() == TinyGPS::GPS_INVALID_HDOP ? 0 : gps.hdop());
    //    Serial.println();
    if (gps.location.isValid())
    {
      Serial.print(gps.location.lat(), 6);
      Serial.print(F(","));
      Serial.print(gps.location.lng(), 6);
      flat = gps.location.lat();
      flon = gps.location.lng();
      lat = String(flat, 6);
      lon = String(flon, 6);
      Serial.println(lat);
      Serial.println(lon);
      return true;
    }
  }
  else
  {
    Serial.print(F("INVALID"));
    return false;

  }
}
