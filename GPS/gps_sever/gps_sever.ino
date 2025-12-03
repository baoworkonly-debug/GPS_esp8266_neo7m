#include <SoftwareSerial.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Wire.h>
#include <TinyGPS++.h>

static String lat_str, lng_str;
TinyGPSPlus gps;
SoftwareSerial ss(4, 5);
#define wi WiFi

#define STASSID "bao"
#define STAPSK "bao123123"
ESP8266WebServer sv(80);

const char web[] PROGMEM = R"=====(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta http-equiv="X-UA-Compatible" content="IE=edge">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Document</title>
</head>
<body>
<div> <p id="data">thoi gian upload data : 10000milis</p>

  <select id="tim">
    <option value="500">0.5s</option>
    <option value="5000">5s</option>
    <option value="10000">10s</option>
    <option value="60000">60s</option>
  </select>>

  <button onclick="tm()" > timer </button>

</div>

</body>
<script>
var intervalTime = 10000;

function changeIntervalTime(time) {
  intervalTime = time;
}

function updateInterval() {
  clearInterval(intervalId);
  intervalId = setInterval(getdata, intervalTime);
}

  let intervalId =    setInterval(getdata,  intervalTime);
      
        function send( e,  i )
        {
        var xhttp = new XMLHttpRequest();
        xhttp.open("GET", "https://script.google.com/macros/s/AKfycbwP3BJx8zDItOnbSsvuU0VZ0oYL2QVww3wqAYxt4gNnIYiPRDq19y7qcNuHdMhJKunX/exec?value1="+ e+"&value2=" +i, true);
 
          {
         if (this.readyState == 4 && this.status == 200) 
           {
            var web = this.responseText ;
           }
          };
      xhttp.send();
        }
    
  function tm()
  {
    
    var thoigian =  document.getElementById("tim").value ;
    document.getElementById("data").innerHTML = "thoi gian upload data : " + thoigian +"milis";
    changeIntervalTime(thoigian ); 
  updateInterval(); 

  }
  function getdata()
  { 
    var xhttp = new XMLHttpRequest();
    xhttp.open("GET", "/data", true);
    
    
    xhttp.onreadystatechange = function()
    {
      if (this.readyState == 4 && this.status == 200) 
      {
        var web = this.responseText ;        
        var arr = web.split("t");
        send(arr[0],arr[1]);
        document.getElementById(data).innerHTML = web ;
      }
    };
   
    xhttp.send();

}
</script>
</html>
  )=====";

void html();
void senddata();

void setup() {
  Serial.begin(9600);
  ss.begin(9600);
  WiFi.begin(STASSID, STAPSK);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Connected! IP address: ");
  Serial.println(WiFi.localIP());

  sv.on("/", html);
  sv.on("/data", senddata);
  sv.begin();
}

void lcs() {
  while (1) {
    if (ss.available() > 0) {

      if (gps.encode(ss.read()))

      {


        if (gps.location.isValid()) {
          float latitude = gps.location.lat();
          lat_str = String(latitude, 6);

          float longitude = gps.location.lng();
          lng_str = String(longitude, 6);

          String k = lat_str + "t" + lng_str;
          sv.send(200, "text/html", String(k));
          break;
        }
      }
    }
  }
}




void senddata() {
  //  String e = "PUBX,00,162202.00,1047.28121,N,10634.65733,E,29.407,G3,29,21,1.833,294.01,-0.047,,1.82,2.83,2.33,5,0,0*77";
  lcs();
  Serial.println("okeyyyd");
}
void html() {
  sv.arg("time");
  String z = FPSTR(web);
  sv.send(200, "text/html", z);
}

void loop() {
  sv.handleClient();
}
