#include <Keypad.h>

const byte ROWS = 4; //列数
const byte COLS = 4; //行数
 
char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
}; //キーパッドの配列

byte rowPins[ROWS] = {9,8,7,6}; // ROWが接続しているピン
byte colPins[COLS] = {5,4,3,2}; // COLが接続しているピン

Keypad keypad=Keypad(makeKeymap(keys),rowPins,colPins,ROWS,COLS); //上記に基づいてキー配列を初期化

void setup(){
  Serial.begin(9600);
}

void loop(){
 char key = keypad.getKey(); //押されたキーを返す
 
  if (key != NO_KEY){
    Serial.println(key);
  }
}