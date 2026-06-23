#define DC_MOTOR_PIN 3

#define MAX_MOTOR_DUTY 150
#define MIN_MOTOR_DUTY 50

void setup() {

  // put your setup code here, to run once:

  pinMode(DC_MOTOR_PIN, OUTPUT);

}

int i = 0;
bool up = true;

void loop() {

  // put your main code here, to run repeatedly:
  if(up){
    i++;
  }else{
    i--;
  }

  if(i >= MAX_MOTOR_DUTY){
    up = false;
  }else if(i <= MIN_MOTOR_DUTY){
    up = true;
  }

  analogWrite(DC_MOTOR_PIN, i);
  delay(100);

}