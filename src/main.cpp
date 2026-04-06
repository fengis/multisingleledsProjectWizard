#include <Arduino.h>

constexpr int blue1 = 53;
constexpr int yellow1 = 51;
constexpr int white1 = 4;
constexpr int green1 = 47;
constexpr int blue2 = 45;
constexpr int yellow2 = 43;
constexpr int white2 = 3;
constexpr int green2 = 39;
constexpr int blue3 = 37;
constexpr int yellow3 = 35;
constexpr int white3 = 5;
constexpr int green3 = 31;
constexpr int blue4 = 29;
constexpr int yellow4 = 27;
constexpr int white4 = 6;
constexpr int green4 = 23;
constexpr int single_end_blue = 22;

constexpr int number_of_leds_in_group = 4;

const int blue_leds[number_of_leds_in_group] = {blue1, blue2, blue3, blue4};
const int yellow_leds[number_of_leds_in_group] = {yellow1, yellow2, yellow3, yellow4};
const int white_leds[number_of_leds_in_group] = {white1, white2, white3, white4};
const int green_leds[number_of_leds_in_group] = {green1, green2, green3, green4};

constexpr int effect_delay = 30;
constexpr int white_write_value = 70;


void setup()
{
  for (int i = 0; i < number_of_leds_in_group; i++)
  {
    pinMode(blue_leds[i], OUTPUT);
    pinMode(yellow_leds[i], OUTPUT);
    pinMode(white_leds[i], OUTPUT);
    pinMode(green_leds[i], OUTPUT);
  }
  pinMode(single_end_blue, OUTPUT);

  //Serial.begin(115200);
}

void singleChase()
{
  static int led_to_light = 0;
  static int color_group = 0;
  
  if (color_group > 3) color_group = 0;
  if (led_to_light > 3) led_to_light = 0;


  /*Serial.print("Color group: ");
  Serial.println(color_group);
  Serial.print("LED to light: ");
  Serial.println(led_to_light);
  */

 
  
  switch (color_group)
  {
  case 0:
    digitalWrite(blue_leds[led_to_light], HIGH);
    color_group++;
    delay(effect_delay);
    digitalWrite(blue_leds[led_to_light], LOW);
    break;

  case 1:
    digitalWrite(yellow_leds[led_to_light], HIGH);
    color_group++;
    delay(effect_delay);
    digitalWrite(yellow_leds[led_to_light], LOW);
    break;

  case 2:
    analogWrite(white_leds[led_to_light], white_write_value);
    color_group++;
    delay(effect_delay);
    analogWrite(white_leds[led_to_light], 0);
    break;

  case 3:
    digitalWrite(green_leds[led_to_light], HIGH);
    color_group++;
    delay(effect_delay);
    digitalWrite(green_leds[led_to_light], LOW);
    if (led_to_light == 3)
    {
      digitalWrite(single_end_blue, HIGH);
      delay(effect_delay);
      digitalWrite(single_end_blue, LOW);
    }
    led_to_light++;
    break;

  }

  
}

void multiChase()
{
  for (int i = 0; i < 5; i++)
  {
    digitalWrite(blue_leds[i], HIGH);
  }

   delay(effect_delay);

  for (int i = 0; i < 5; i++) 
  {
    digitalWrite(blue_leds[i], LOW);
  }

  for (int i = 0; i < 4; i++)
  {
    digitalWrite(yellow_leds[i], HIGH);
  }
  
  delay(effect_delay);

  for (int i = 0; i < 4; i++)
  {
    digitalWrite(yellow_leds[i], LOW);
    analogWrite(white_leds[i], white_write_value);
  }

  delay(effect_delay);

  for (int i = 0; i < 4; i++)
  {
    analogWrite(white_leds[i], 0);
    digitalWrite(green_leds[i], HIGH);
  }

  delay(effect_delay);

  for (int i = 0; i < 4; i++)
  {
    digitalWrite(green_leds[i], LOW);
  }

}

void loop()
{
  singleChase();
}