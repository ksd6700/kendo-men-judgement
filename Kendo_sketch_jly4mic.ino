#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>
#include <math.h>

AudioPlaySdWav playWav1;
AudioAmplifier amp1;
AudioOutputAnalog dac1;

AudioConnection patchCord1(playWav1, 0, amp1, 0);
AudioConnection patchCord2(amp1, 0, dac1, 0);

const int LED = 2;
const int MIC  = A1;
const int SENS = A2;

const unsigned long EFFECT_TIME = 5000;
const unsigned long POST_PLAY_WAIT = 1000;

unsigned long lastHit = 0;

bool effectActive = false;
unsigned long effectStart = 0;

unsigned long nextPlayTime = 0;
unsigned long coolDownStart = 0;

enum State
{
  IDLE,
  WAIT_MEN_START,
  PLAYING_MEN,
  WAIT_BEFORE_YARU,
  WAIT_YARU_START,
  PLAYING_YARU,
  COOL_DOWN
};

State state = IDLE;

void playRandomMen()
{
  int n = random(1, 4);

  char filename[20];
  sprintf(filename, "men%d.wav", n);

  Serial.print("MEN: ");
  Serial.println(filename);

  playWav1.play(filename);

  delay(5);
}

void playRandomYaru()
{
  int n = random(1, 10);

  char filename[20];
  sprintf(filename, "yaru%d.wav", n);

  Serial.print("YARU: ");
  Serial.println(filename);

  playWav1.play(filename);

  delay(5);
}

void updateLedEffect()
{
  if (!effectActive)
  {
    analogWrite(LED, 0);
    return;
  }

  unsigned long elapsed =
    millis() - effectStart;

  if (elapsed > EFFECT_TIME)
  {
    effectActive = false;
    analogWrite(LED, 0);
    return;
  }

  // 最初の500msは高速ストロボ

  if (elapsed < 500)
  {
    analogWrite(
      LED,
      ((millis() / 15) & 1)
      ? 255
      : 0
    );

    return;
  }

  // 呼吸しながら減衰

  float envelope =
    1.0f -
    min(
      (elapsed - 500) / 4500.0f,
      0.95f
    );

  float breath =
    (
      sin(
        millis() * 0.015f
      ) + 1.0f
    ) * 0.5f;

  int brightness =
    (int)(
      255.0f *
      envelope *
      breath
    );

  analogWrite(
    LED,
    brightness
  );
}

void setup()
{
  pinMode(LED, OUTPUT);


  analogWriteFrequency(LED, 1000);

  Serial.begin(115200);

  AudioMemory(12);

  amp1.gain(1.0);

  if (!SD.begin(BUILTIN_SDCARD))
  {
    Serial.println("SD ERROR");

    while (1);
  }

  randomSeed(micros());

  Serial.println("READY");
}

void loop()
{
    // 中心値を取得
    int center = analogRead(MIC);

    // 感度調整（可変抵抗）
    int threshold = map(
        analogRead(SENS),
        0,
        1023,
        800,
        1023
    );

    int peak = 0;
    int overCount = 0;

    // 最大変化量を測定
    for (int i = 0; i < 150; i++)
    {
        int v = analogRead(MIC);

        int diff = abs(v - center);

        if (diff > peak)
            peak = diff;

        if (diff > threshold)
            overCount++;
    }

    bool micHit = (overCount >= 5);


  static unsigned long lastPrint = 0;

if (millis() - lastPrint > 1000)
{
    lastPrint = millis();

    Serial.print("CENTER=");
Serial.print(center);

Serial.print(" PEAK=");
Serial.print(peak);

Serial.print(" TH=");
Serial.print(threshold);

Serial.print(" HIT=");
Serial.println(micHit);
}

  // 面ヒット

if (
    state == IDLE &&
    micHit &&
    millis() - lastHit > 500
)
{
    lastHit = millis();

    Serial.print("HIT! PEAK=");
    Serial.print(peak);
    Serial.print(" CENTER=");
    Serial.println(center);

    Serial.println("HIT MIC");

    playRandomMen();

    state = WAIT_MEN_START;

    effectActive = true;
    effectStart = millis();
}

  switch(state)
  {
    case IDLE:
      break;

    case WAIT_MEN_START:

      if (playWav1.isPlaying())
      {
        state = PLAYING_MEN;
      }

      break;

    case PLAYING_MEN:

      if (!playWav1.isPlaying())
      {
        nextPlayTime = millis() + 30;

        state = WAIT_BEFORE_YARU;
      }

      break;

    case WAIT_BEFORE_YARU:

      if (millis() >= nextPlayTime)
      {
        playRandomYaru();

        state = WAIT_YARU_START;
      }

      break;

    case WAIT_YARU_START:

      if (playWav1.isPlaying())
      {
        state = PLAYING_YARU;
      }

      break;

    case PLAYING_YARU:

      if (!playWav1.isPlaying())
      {
        coolDownStart = millis();

        state = COOL_DOWN;

        Serial.println("PLAY FINISHED");
      }

      break;

    case COOL_DOWN:

      if (
        millis() - coolDownStart >
        POST_PLAY_WAIT
      )
      {
        state = IDLE;

        Serial.println("READY FOR NEXT HIT");
      }

      break;
  }

  updateLedEffect();
}