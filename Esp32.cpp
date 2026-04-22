#include <WiFi.h>
#include "esp_camera.h"
#include "driver/ledc.h"

// Wi-Fi credentials
const char* ssid = "Comlab";
const char* password = "comlab!p4ss";


#define LEDC_TIMER_BIT LEDC_TIMER_8_BIT
#define LEDC_BASE_FREQ 5000

#include <WebServer.h>
WebServer server(80);

// Camera pin configuration for AI-Thinker module
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22


// --- Web UI ---
void handleRoot() {
  server.send(200, "text/html", R"rawliteral(
 <!DOCTYPE html>
<html>
<head>
    <title>ESP32-CAM Robot</title>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <style>
        html, body {
            margin: 0; padding: 0; overflow: hidden;
            background: black; color: white; font-family: sans-serif;
            height: 100%; width: 100%;
        }
        #video {
            position: absolute; top: 0; left: 0;
            width: 100%; height: 100%;
            object-fit: cover; z-index: 1;
        }
        #joystick {
            position: absolute; bottom: 10%; left: 5%;
            width: 150px; height: 150px; z-index: 2;
        }
        .status {
            position: absolute; top: 10px; right: 10px;
            z-index: 3; font-size: 20px;
            background-color: #ffffff4d;
            width: 140px; height: 150px;
            border-radius: 1rem;
        }
    </style>
</head>
<body>
    <img id="video" src="/stream" />
    <div id="joystick"></div>
    <div class="status"></div>

    <script src="https://cdnjs.cloudflare.com/ajax/libs/nipplejs/0.9.0/nipplejs.min.js"></script>
    <script>
        const joystick = nipplejs.create({
            zone: document.getElementById('joystick'),
            mode: 'static',
            position: { left: '50px', bottom: '50px' },
            color: 'white',
            size: 120,
        });

        let lastDir = "";

        joystick.on('move', function (evt, data) {
            if (data && data.angle) {
                const angle = data.angle.degree;
                let dir = "";
                if (angle >= 45 && angle < 135) dir = "FWD";
                else if (angle >= 135 && angle < 225) dir = "LEFT";
                else if (angle >= 225 && angle < 315) dir = "BACK";
                else dir = "RIGHT";

                if (dir !== lastDir) {
                    send(dir);
                    lastDir = dir;
                }
            }
        });

        joystick.on('end', function () {
            send("STOP");
            lastDir = "";
        });

        function send(dir) {
            fetch('/cmd', {
                method: 'POST',
                headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
                body: 'dir=' + dir
            });
        }
    </script>
</body>
</html>
  )rawliteral");
}

// --- MJPEG Streaming ---
void handleStream() {
  WiFiClient client = server.client();
  String response = "HTTP/1.1 200 OK\r\n";
  response += "Content-Type: multipart/x-mixed-replace; boundary=frame\r\n\r\n";
  server.sendContent(response);

  while (client.connected()) {
    camera_fb_t *fb = esp_camera_fb_get();
    if (!fb) {
      Serial.println("Camera capture failed");
      continue;
    }

    response = "--frame\r\nContent-Type: image/jpeg\r\n\r\n";
    server.sendContent(response);
    server.sendContent((const char*)fb->buf, fb->len);
    server.sendContent("\r\n");
    esp_camera_fb_return(fb);
    delay(50);
  }
}

// --- Setup ---
void setup() {
  Serial.begin(115200);

  // Camera setup
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_QVGA;
  config.jpeg_quality = 10;
  config.fb_count = 2;

  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err);
    return;
  }

  // Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
  Serial.println("\nWiFi connected");
  Serial.print("Access your robot at: http://");
  Serial.println(WiFi.localIP());

// Use built-in camera stream handler
server.on("/", handleRoot);

server.on("/stream", HTTP_GET, handleStream);
server.on("/cmd", HTTP_POST, []() {
  if (server.hasArg("dir")) {
    String dir = server.arg("dir");
    sendToArduino(dir);
    Serial.println("Sent to Arduino: " + dir);
    server.send(200, "text/plain", "OK");
  } else {
    server.send(400, "text/plain", "Missing 'dir'");
  }
});
 
}

void sendToArduino(String dir) {
  Serial.println(dir);
}

void loop() {
  server.handleClient();
}