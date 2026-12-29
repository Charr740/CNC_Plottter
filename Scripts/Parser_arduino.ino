#include <AccelStepper.h>
#include <MultiStepper.h>
bool end_con = false;
bool x_found =false;
bool y_found=false;
bool g_found=false;
char char_temp ={};
bool pen_state_target =false; //false means the pen will be down 
String string_temp_x = {};
String string_temp_y = {};
void setup() {
  Serial.begin(9600);
}

void loop() {
  while (end_con == false && Serial.available() > 0){
    char_temp = Serial.read();//holding single byte in a char
    if (char_temp=='x'|| char_temp=='X') {
      x_found = 1 ;
      y_found = 0;
      g_found = 0;
    }//check for current byte being char x
    if (char_temp=='y'|| char_temp=='Y') {
      x_found = false ;
      y_found = true;
      g_found = false;
    }//Check for char Y
    if (char_temp=='G') {
      x_found = false ;
      y_found = false;
      g_found = true;
    }//check for char G
    if (char_temp==' ') {
      x_found = false ;
      y_found = false;
      g_found = false;
    }//Check for char space
    if ((char_temp>='0'||char_temp<='9') && x_found==true){//check for integir
    string_temp_x += char_temp;//temporarily hold and/or append char in byte into a string 
    }
    if ((char_temp>='0'||char_temp<='9') && y_found==true){
    string_temp_x += char_temp;//Same as previous loop but for y 
    }
    if ((char_temp=='0'||char_temp=='1') && g_found==true){
    pen_state_target = true ;
    }//defines penstate
    if (char_temp=='.'&& y_found==true){
    string_temp_y += char_temp;
    }//appends period to current number being built in temp string
    if (char_temp=='.'&& x_found==true){
    string_temp_x += char_temp;
    }//same as previous loop but for x 
    if (char_temp=='F'){
    end_con=true;
    }//checks for end condition of char F
  }//big while loop
  while (Serial.available()>0){
  Serial.read();
  }//loop clears cache 
  float x_pos = string_temp_x.toFloat();//turns temp number string into float 
  float y_pos = string_temp_y.toFloat();

}//void loop
