/* IRremote Library https://github.com/Arduino-IRremote/Arduino-IRremote */
/* IRremote Code https://www.makerguides.com/ir-receiver-remote-arduino-tutorial/ */
/* Arduino Code https://www.makerguides.com/servo-arduino-tutorial/#Servo_control */
/* RFID Code https://docs.arduino.cc/learn/built-in-libraries/software-serial/ and 13.56MHZ_RFID_Manual.pdf data sheet*/

// RACHEL LEADLAY.  ISU "Drawing Robot".  NOV/20/2025
//Known Bugs: when using the RFID card reader, if you hold it on for too long, the program will run the code twice. Is this a big deal? not really no. But it's not exactly amazing either
#include <IRremote.hpp>
#include <Servo.h>

//intializing and including my card reader
#include <SoftwareSerial.h>
SoftwareSerial cardSerial(9, 10); // 9-TXD, 10-RXD on reader

//intializing my three servos
Servo leftWheel; 
Servo rightWheel; 
Servo penServo;

bool pendown = 0; // intializing my pen up or down (up is 1, down is 0)

//defining my key binds for each action, and their respective button being called 
#define KEY_FORWARDS 25 // ^ IN car moves forwards
#define KEY_BACKWARDS 51 // v car goes back
#define KEY_LEFT 30 // < car turns left
#define KEY_RIGHT 45 // > car turns right
#define KEY_OK 42 //stop car
#define KEY_PAUSE 76 // up / down pen
#define KEY_RESTART 120 // small circle 
#define KEY_REWIND 52 // large circle left
#define KEY_FASTF 85 // large cirle right
#define KEY_NETFLIX 75 // square 
#define KEY_DISNEY 17 //triangle 

//being able to set the "speed" that I wish the car to go to, each are adjusted for MY SPECIFIC servos!
#define LEFT_FORWARDS 80
#define LEFT_STOP 90
#define LEFT_BACKWARDS 100

#define RIGHT_FORWARDS 79
#define RIGHT_STOP 90
#define RIGHT_BACKWARDS 97

//functions prototypes
void stopCar(); // function to stop the wheels from turning / pause the car
void goForwards(); // function to make the car drive forwards
void turnRight(); // function to make the car turn right
void turnLeft(); // function to make the carn turn left
void goBackwards(); // function to make the car go backwards
void movePen(); // moves pen up/down via the previously set position
void penUp(); // pen moves up / out of the way
void penDown(); // pen moves down / onto the paper

void drawSquare(); // draws a square path
void drawTriangle(); // draws triangle path 
void drawCircleRight(); // draws larger circle path going in the direction of right 
void drawCircleLeft(); // draws larger circle path going in the direction of left
void drawSmallCircleR(); // draws small circle

void getIrCommand(); // function to recieve IR commands (when the buttons are pressed) and decide what will happen after button presses
void getRFID(); // function to recieve card reader signals (and act accordingly)

//set up and main loop 
void setup() {
    Serial.begin(9600);
    Serial.println("Arduino Ready!");

    // Start the receiver on pin 11
    Serial.println("IrReceiver.begin");
    IrReceiver.begin(11, ENABLE_LED_FEEDBACK);
    
    // configure the serial communications with the card reader
    Serial.println("cardSerial.begin(9600);");
    cardSerial.begin(9600);  // set the data rate for the SoftwareSerial port
    Serial.println("cardSerial.write(0x02);");
    cardSerial.write(0x02);  // send "automatically read serial number" search command to card reader
    
    
    // set up servo motors
    Serial.println("attach servos");
    rightWheel.attach(5); // start the right servo at pin 5
    leftWheel.attach(4); // start the left servo at pin 4
    penServo.attach(3); // start pen servo at pin 3
    
    //initializing all of my servos -- 90 degrees for continuous this means stopped, and pen will just be pointed downwards
    penServo.write(90); 
    rightWheel.write(RIGHT_STOP);
    leftWheel.write(LEFT_STOP);

    Serial.println("Setup done!");
}

void loop() {

    getIrCommand();

    getRFID();
   
}

//functions down below

//this function stops the wheels from rolling by setting both left and right wheel to 90 degrees **it doesn't change the pen angle
void stopCar(){
  Serial.println("stop!");
  leftWheel.write(LEFT_STOP);
  rightWheel.write(RIGHT_STOP);
}
//this function allows for the car to roll forwards at a set "speed" which was previously declared above. 
//For this to succeed, it's important that you have the correct wheel to go forwards and back (becuase they are on opposite sides so are practically 'flipped')
void goForwards(){
  Serial.println("forwards!");
  rightWheel.write(RIGHT_FORWARDS);
  leftWheel.write(LEFT_BACKWARDS);
}
//this function allows for the car to turn right at a set "speed"-- and in a way angle. 
void turnRight(){
  Serial.println("right!");
  leftWheel.write(LEFT_BACKWARDS);
  rightWheel.write(RIGHT_BACKWARDS);
}
//this function allows for the car to turn left at a set "speed" or angle
void turnLeft(){
  Serial.println("left!");
  leftWheel.write(LEFT_FORWARDS);
  rightWheel.write(RIGHT_FORWARDS);
}
//this function allows for the car to move backwards at a set "speed" which was previously declared
void goBackwards(){
  Serial.println("back!");
  rightWheel.write(RIGHT_BACKWARDS);
  leftWheel.write(LEFT_FORWARDS);
}
/*this function moves the pen up and down by using a boolean that changes when it's called so that it would go either up or down depending on it's last position, it also
uses the functions penDown() and penUp() to refer to what position it should be in at that time.*/
void movePen(){
  if(pendown){ // every time bool is true, meaning that it will be moved out of the way and not write on the page
      penUp();
      pendown = 0; // setting the bool so that next time it will be false and the pen will go down next key press
  }
  else{ // every time the bool is false, or it has been pressed for a SECOND time, the pen goes back down 
    penDown();
    pendown = 1; // setting the bool so that next time it will be tue and the pen will go up next key press
  }
}
//this function sets the pen to down onto the paper-- setting the servo to 0 degrees
void penDown(){
  Serial.println("down!");
  penServo.write(0);

}
//this function sets the pen to go up and out of the way of the paper so it doesn't draw-- setting the servo to 90 degrees 
void penUp(){
  Serial.println("up!");
  penServo.write(90);
}
//this function draws a square by placing the pen down, going forwards, picking the pen up, turning 90 degrees, placing the pen back down and repeating this sequence 4 times to form a square
void drawSquare(){
  Serial.println("Square");

  for(int i = 0; i < 4; i++){
    penDown();
    goForwards(); // going forwards to form one side
    delay(1500);
    stopCar();

    penUp();
    turnRight(); // turning 90 degrees
    delay(1200);
    stopCar();

    goBackwards();  // recallibrating from the 90 degree turn (because it isn't exact...)
    delay(1125);
    stopCar();
  }

  penUp();

}
/*this function draws a right angle isosceles triangle. it goes up, turns to form a 45 degree angle, forwards to compelete the hypotenuse, then turning to form another 
45 degrees and forwards once more to complete the triangle.*/
void drawTriangle(){
  Serial.println("Triangle");

    penDown(); // going forwards to form left side
    goForwards();
    delay(1500);
    stopCar();

    penUp();
    turnRight(); // turning 135 degrees to form 45 degree corner angle
    delay(1800);
    stopCar();

    goBackwards(); // recallibraiton from the turning
    delay(1125);
    stopCar();

    penDown(); // going forwards to form hypotenuse (longer than others)
    goForwards();
    delay(1600);
    stopCar();

    penUp();
    turnRight(); // turning 135 degrees to form 45 degree corner angle
    delay(1800);
    stopCar();

    goBackwards(); // recallibraiton from the turning
    delay(1125);
    stopCar();

    penDown(); // going forwards to form botton side
    goForwards();
    delay(1200);
    stopCar();

    penUp();
    turnRight(); // turning 90 degrees
    delay(1600);
    stopCar();

    goBackwards();  // recallibrating from the 90 degree turn (because it isn't exact...)
    delay(1125);
    stopCar();

    penUp(); //up

}
//this function draws a larger (around the same size as the other drawings) circle by turning right
void drawCircleRight(){
  
  Serial.println("Circle Right");
  penDown();//down

  rightWheel.write(RIGHT_FORWARDS+7); // adjusting speed to be slower
  leftWheel.write(LEFT_BACKWARDS+7); // adjusting speed to be faster (altogether creating a larger circle radius / circumferance)
  delay(8000);
  stopCar();

  penUp(); //up
}
//this function draws a larger (around the same size as the other drawings) circle by turning left
void drawCircleLeft(){

  Serial.println("Circle Left");
  penDown();//down

  rightWheel.write(RIGHT_BACKWARDS+7); // adjusting the speed to be faster
  leftWheel.write(LEFT_FORWARDS+7); // adjusting speed to be slower (altogether creating a larger circle radius / circumferance)
  delay(8000);
  stopCar();

  penUp(); //up
}
//this function draws a smaller (than the other two) circle by turning right
void drawSmallCircleR(){
  Serial.println("Small circle right");
  penDown(); 

  leftWheel.write(LEFT_BACKWARDS); // pretty much creating a circle "on spot"
  rightWheel.write(RIGHT_BACKWARDS);
  delay(6000);
  stopCar();
  penUp();

}

/* this function gets the IR commands from the remote. It waits for a button on the remote to be pressed (and of course to be in the vacinity of the reader) and then decodes it. 
 It then prints out the key code that has been decoded (if there was anything to decode) and it assigns the variable "keyCode" to that number. This allows for the next part of
deciding which buttons do what to work (it will go through certain codes and assing binds and actions for the servos to do)*/
void getIrCommand(){

    if (IrReceiver.decode()) { // if a button has been pressed

      if (IrReceiver.decodedIRData.protocol == NEC) {  // works for the Roku remote; decoding the previous button via struct and class
        
        int keyCode = IrReceiver.decodedIRData.command;  // this structure was built by the 'decode()' function call above
        Serial.print("Received key code:");
        Serial.println(keyCode);

        // deal with the key codes
        if (keyCode == KEY_FORWARDS) { // if up arrow has been pressed
          goForwards(); // car moves forwards until it gets another commmand 
        }
        else if(keyCode == KEY_BACKWARDS) { // if down arrow has been pressed
          goBackwards(); // car moves backwards until it gets another commmand 
        }
        else if(keyCode == KEY_LEFT) { // if left arrow has been pressed
          turnLeft(); // car turns left until it gets another commmand 
        }
        else if(keyCode == KEY_RIGHT) { // if right arrow has been pressed
          turnRight(); // car turns right until it gets another commmand 
        }
        else if(keyCode == KEY_PAUSE) { // if "OK" button has been pressed
          movePen(); // pen moves either out of the way or onto the page depending on bool 
        }
        else if(keyCode == KEY_OK){ // if play/pause button has been pressed
          stopCar(); // car stops moving until further command (wheel specific)
        }
        else if(keyCode == KEY_NETFLIX){ // if "Netflix" button has been pressed
          drawSquare(); // car moves pen downwards, draws a square, and lifts again
        }
        else if(keyCode == KEY_DISNEY){ // if "Disney" button has been pressed
          drawTriangle(); // car moves pen down, draws a right angle triangle, and lifts again
        }
        else if(keyCode == KEY_REWIND){ // if rewind button has been pressed
          drawCircleLeft(); // car draws a large circle starting by going left
        }
        else if(keyCode == KEY_FASTF){ // if fast fowards button has been pressed
          drawCircleRight(); // car draws a large circle starting by going right 
        }
        else if(keyCode == KEY_RESTART){ // if the "restart" key -- the one that looks like a winding circle is pressed
          drawSmallCircleR(); // draw a smaller circle beginning by going to the right
        }
      }

      IrReceiver.resume(); // listen for another IR signal
    }
}

/* this function gets the Card Reader input (once a card has been presented) and reads through their serial number identifiers, saving them to one array (serialNum[4]) to make for 
easy comparison later on. Once all of the serial numbers have been read and saved, it prints it out before doing further matching (which card does what in if statements) */
void getRFID(){
  
  int serialNum[4]; // one card's serial number (i have set 4 to be the max because it was the lowest amount of numbers I had from my cards -- ie. easier haha)
  int byteReader = 0; // counter for seeing how many bytes that you've read so far from the serial number

  while(cardSerial.available() && byteReader < 4){ // finding serial number for 4 byte card (techincally you can do ones that are more than four, but if they're all the same number you're kind of screwed)
    int readByte = cardSerial.read(); // move what you've read to an integer for comparison 
    serialNum[byteReader] = readByte; 
    byteReader++; // increase so that it knows you've read one number
    delay(50);   // allow the reader to catch up
  } 

  if(byteReader == 4){ // there's a card that's been read (gone through loop 4 times and read 4 serial numbers)
    Serial.print("Serial number: ");
    for(int j = 0; j < 4; j++){
      Serial.print(serialNum[j]);
      Serial.print(" ");
    }
    Serial.println();

  //match the cards test
    if(serialNum[0] == 41 && serialNum[1] == 9 && serialNum[2] == 86 && serialNum[3] == 156){ // University College Dublin card (SQUARE)
      drawSquare();
      Serial.println("Square");

    }
    else if(serialNum[0] == 212 && serialNum[1] == 226 && serialNum[2] == 180 && serialNum[3] == 178){ // the card that says "Elite Member (TRIANGLE)
      drawTriangle();
      Serial.println("Triangle");
  
    }
    else if(serialNum[0] == 98 && serialNum[1] == 163 && serialNum[2] == 198 && serialNum[3] == 138){ // Hilton purple card (LARGE CIRCLE GOING RIGHT)
      drawCircleRight();
      Serial.println("Right Circle ");

    }
    else if(serialNum[0] == 54 && serialNum[1] == 63 && serialNum[2] == 151 && serialNum[3] == 2){ //SMALL CIRCLE GOING RIGHT
      drawSmallCircleR();
      Serial.println("Small Circle ");

    }
    else if(serialNum[0] == 228 && serialNum[1] == 131 && serialNum[2] == 135 && serialNum[3] == 69){ // (LARGE CIRCLE GOING LEFT)
      drawCircleLeft();
      Serial.println("Left Circle");

    }
    else{
      Serial.println("Not one of the cards");
    }

  }
}
