#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// ------------------ LCD Setup ------------------
LiquidCrystal_I2C lcd(0x27,16,2); // 16x2 LCD

// ------------------ Keypad Setup ------------------
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {9,8,7,6};
byte colPins[COLS] = {5,4,3,2};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// ------------------ Global Variables ------------------
String inputBuffer = "";         
String lettersBuffer = "";       
String numbersBuffer = "";       

#define MAX_WORDS 10
String wordLetters[MAX_WORDS];   
String wordNumbers[MAX_WORDS];   
int wordCount = 0;

// ------------------ Binary codes & random numbers ------------------
struct BinaryLetter {
  String code;
  char letter;
  int number;
};

BinaryLetter binaryTable[] = {
  {"01000001",'A',24}, {"01000010",'B',88}, {"01000011",'C',53}, {"01000100",'D',17}, {"01000101",'E',41},
  {"01000110",'F',69}, {"01000111",'G',36}, {"01001000",'H',92}, {"01001001",'I',11}, {"01001010",'J',77},
  {"01001011",'K',5}, {"01001100",'L',63}, {"01001101",'M',29}, {"01001110",'N',80}, {"01001111",'O',44},
  {"01010000",'P',98}, {"01010001",'Q',3}, {"01010010",'R',57}, {"01010011",'S',20}, {"01010100",'T',65},
  {"01010101",'U',12}, {"01010110",'V',84}, {"01010111",'W',47}, {"01011000",'X',31}, {"01011001",'Y',71}, {"01011010",'Z',9}
};
const int BINARY_TABLE_SIZE = sizeof(binaryTable)/sizeof(BinaryLetter);

// ------------------ Helper Functions ------------------
char binaryToChar(String code){
  for(int i=0;i<BINARY_TABLE_SIZE;i++){
    if(binaryTable[i].code == code) return binaryTable[i].letter;
  }
  return '?';
}

int letterToNumber(char c){
  for(int i=0;i<BINARY_TABLE_SIZE;i++){
    if(binaryTable[i].letter == c) return binaryTable[i].number;
  }
  return 0;
}

void pushLetter(char c){
  lettersBuffer += c;
  int n = letterToNumber(c);
  if(n>0){
    if(numbersBuffer.length()>0) numbersBuffer += ",";
    numbersBuffer += String(n);
  }
  refreshLCD();
}

void refreshLCD(){
  lcd.clear();
  String top = lettersBuffer + inputBuffer;
  if(top.length() > 16) top = top.substring(top.length()-16);
  lcd.setCursor(0,0);
  lcd.print(top);

  lcd.setCursor(0,1);
  lcd.print(numbersBuffer);
}

void submitLetter(){
  if(inputBuffer.length() == 0) return;
  char c = binaryToChar(inputBuffer);
  if(c == '?'){
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("ERROR");
    delay(2000);
    inputBuffer = ""; 
    refreshLCD();
    return;
  }
  inputBuffer = "";
  pushLetter(c);
}

void submitWord(){
  submitLetter();

  if(wordCount < MAX_WORDS){
    wordLetters[wordCount] = lettersBuffer;
    wordNumbers[wordCount] = numbersBuffer;
    wordCount++;
  }

  lcd.clear();
  int row = 0;
  for(int i=0; i<wordCount; i++){
    String top = wordLetters[i];
    if(top.length() > 16) top = top.substring(top.length()-16);
    lcd.setCursor(0,row);
    lcd.print(top);

    String bottom = wordNumbers[i];
    if(bottom.length() > 16) bottom = bottom.substring(bottom.length()-16);
    lcd.setCursor(0,row+1);
    lcd.print(bottom);

    row += 2;
    if(row > 1) break;
  }

  lettersBuffer = "";
  numbersBuffer = "";
  inputBuffer = "";
}

void deleteLastLetter(){
  if(lettersBuffer.length() > 0){
    lettersBuffer.remove(lettersBuffer.length()-1);
    int lastComma = numbersBuffer.lastIndexOf(",");
    if(lastComma != -1){
      numbersBuffer = numbersBuffer.substring(0,lastComma);
    } else {
      numbersBuffer = "";
    }
    refreshLCD();
  } else if(inputBuffer.length() > 0){
    inputBuffer.remove(inputBuffer.length()-1);
    refreshLCD();
  }
}

void clearCurrentWord(){
  lettersBuffer = "";
  numbersBuffer = "";
  inputBuffer = "";
  refreshLCD();
}

void fullRestart(){
  clearCurrentWord();
  for(int i=0;i<MAX_WORDS;i++){
    wordLetters[i] = "";
    wordNumbers[i] = "";
  }
  wordCount = 0;
  lcd.clear();
  refreshLCD();
}

void insertSeparator(){
  pushLetter('T'); pushLetter('R'); pushLetter('C');
}

// ------------------ Keypad Handler ------------------
void handleKeypad(){
  char key = keypad.getKey();
  if(!key) return;

  if(key=='0' || key=='1'){
    inputBuffer += key;
    refreshLCD();
  }
  else if(key=='A'){
    submitLetter();
  }
  else if(key=='D'){
    submitWord();
  }
  else if(key=='*'){
    deleteLastLetter();
  }
  else if(key=='#'){
    clearCurrentWord();
  }
  else if(key=='B'){
    fullRestart();
  }
  else if(key=='C'){
    insertSeparator();
  }
}

// ------------------ Setup ------------------
void setup(){
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.print("Binary Input");
  delay(1000);
  lcd.clear();
  refreshLCD();
}

// ------------------ Loop ------------------
void loop(){
  handleKeypad();
}
