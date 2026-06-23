#include <Wire.h>             //I2Cのヘッダファイル
#include <Adafruit_SSD1306.h> //SSD1306のヘッダファイル
Adafruit_SSD1306 display(-1); //RSTピンがない互換品を使用するので-1を指定
 
void setup() {
   
  display.begin(SSD1306_SWITCHCAPVCC,0x3C); //I2Cアドレスの設定
  display.setTextColor(WHITE);              //色の設定（白）
  display.setTextSize(2);                   //文字サイズ設定
  display.clearDisplay();                   //画面クリア
 
}
 
void loop() {
   
  display.clearDisplay();    //画面クリア   
  display.setCursor(0,0);    //左上にカーソルを移動
  display.println("Hello");  //文字列挿入
  display.display();         //描画バッファの内容を画面に表示
  delay(1000);               //1秒間待ち
 
  display.clearDisplay(); 
  display.setCursor(0,16);   //下段にカーソルを移動（32/2＝16） 
  display.println("World");
  display.display();
  delay(1000); 
 
}
//ここまで