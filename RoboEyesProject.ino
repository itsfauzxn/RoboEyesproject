#include <Adafruit_SSD1306.h>
#include <FluxGarage_RoboEyes.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET     -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
RoboEyes<Adafruit_SSD1306> roboEyes(display); 

// Variabel untuk mengatur siklus waktu animasi
unsigned long eventTimer = 0;
int animationState = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); 
  }

  roboEyes.begin(SCREEN_WIDTH, SCREEN_HEIGHT, 100);
  roboEyes.setAutoblinker(ON, 3, 2);
  roboEyes.setIdleMode(ON, 2, 2);
  roboEyes.open();

  // Mode Penasaran: mata terluar akan membesar jika melirik ke ujung layar
  roboEyes.setCuriosity(ON); 

  // Catat waktu mulai
  eventTimer = millis();
}

void loop() {
  // Update gambar setiap frame (Wajib ada dan tanpa delay)
  roboEyes.update();

  // --- SIKLUS EKSPRESI (Berubah setiap 4 detik) ---
  if (millis() - eventTimer >= 4000) {
    eventTimer = millis(); // Reset timer
    animationState++;      // Lanjut ke animasi berikutnya
    
    if (animationState > 5) {
      animationState = 0;  // Kembali ke awal jika sudah selesai
    }

    // Reset modifier tambahan sebelum ganti ekspresi baru
    roboEyes.setHFlicker(OFF);
    roboEyes.setSweat(OFF);
    
    // State machine untuk ekspresi
    switch (animationState) {
      case 0:
        // Kembali normal
        roboEyes.setMood(DEFAULT);
        roboEyes.setPosition(DEFAULT);
        break;
        
      case 1:
        // Senang dan tertawa
        roboEyes.setMood(HAPPY);
        roboEyes.anim_laugh(); // Animasi mata berguncang naik-turun
        break;
        
      case 2:
        // Bingung
        roboEyes.setMood(DEFAULT);
        roboEyes.anim_confused(); // Animasi mata berguncang kiri-kanan
        break;
        
      case 3:
        // Marah sambil bergetar
        roboEyes.setMood(ANGRY);
        roboEyes.setHFlicker(ON, 2); // Getaran horizontal amplitudo 2px
        break;
        
      case 4:
        // Lelah, berkeringat, dan menunduk
        roboEyes.setMood(TIRED);
        roboEyes.setSweat(ON); // Memunculkan tetesan keringat animasi
        roboEyes.setPosition(S); // Melirik ke bawah (South)
        break;
        
      case 5:
        // Kaget / Kedip paksa
        roboEyes.setPosition(DEFAULT);
        roboEyes.blink(); // Memaksa mata berkedip
        break;
    }
  }
}