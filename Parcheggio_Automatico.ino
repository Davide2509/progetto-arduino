#include <Servo.h>
#include <string.h>
Servo servo[2]; // libreria servo comando
const int ap=170,ch=90; // angolo di apertura e chiusura servo
int disp7seg[7]={2,3,4,5,6,7,8}; //pin display 7 segmenti
// matrice per visualizzare i numeri sul display a 7 segmenti
int display[10][7]={HIGH,HIGH,HIGH,HIGH,HIGH,HIGH,LOW,  //zero
                    LOW,HIGH,HIGH,LOW,LOW,LOW,LOW,      //uno
                    HIGH,HIGH,LOW,HIGH,HIGH,LOW,HIGH,   //due 
                    HIGH,HIGH,HIGH,HIGH,LOW,LOW,HIGH,   //tre
                    LOW,HIGH,HIGH,LOW,LOW,HIGH,HIGH,    //quattro
                    HIGH,LOW,HIGH,HIGH,LOW,HIGH,HIGH,   //cinque
                    HIGH,LOW,HIGH,HIGH,HIGH,HIGH,HIGH,  //sei
                    HIGH,HIGH,HIGH,LOW,LOW,LOW,LOW,     //sette
                    HIGH,HIGH,HIGH,HIGH,HIGH,HIGH,HIGH, //otto
                    HIGH,HIGH,HIGH,HIGH,LOW,HIGH,HIGH   //nove           
                    };
int postil=9; //posti liberi iniziali
int serv[2]={22,23};// pin dei due servo comandi
int sensori[4]={24,25,26,27}; // pin dei quattro sensori ingresso e uscita
int entraesci[4]; //int apri1,apri2,chiudi1,chiudi2;
int led[3]={28,10,29}; // led rosso, led giallo, led verde
boolean sbarraaperta[2]={false,false}; 
// prototipi delle funzioni
void apri(Servo s ,int x); // apertura sbarra parcheggio per l'ingresso e l'uscita 
void chiudi(Servo s ,int x); // chiusura sbarra parcheggio per l'ingresso e l'uscita
void posti(int d7s[7], int dis[10][7], int n); // visualizza i posti disponibili sul display
// funzione per il setup dei sensori led e servomotori
void setup(){
 for (int i=0;i<7;i++){
    pinMode(disp7seg[i], OUTPUT);
  } 
  for (int i=0; i<2; i++){
    pinMode(serv[i],OUTPUT);
  }
  for (int i=0; i<4; i++){
    pinMode(sensori[i],INPUT);
  }
  for (int i=0; i<3; i++){
    pinMode(led[i],OUTPUT);
  }
  for (int i=0; i<2; i++){
    servo[i].attach(serv[i],400,2400);
    servo[i].write(ch);
  }   
  posti(disp7seg, display,postil);
  digitalWrite(led[2],HIGH);
  Serial.begin(9600);
} 
// funzione loop
void loop(){
  // visualizza i posti disponibili sul display
  if (servo[0].read()==ch && servo[1].read()==ch){
    posti(disp7seg, display,postil);
  }     

  // lettura dei dati dai sensori
  for (int i=0; i<4; i++){
    entraesci[i]=digitalRead(sensori[i]);
  }

  //Ingresso Parcheggio
  if (entraesci[0]==0 && entraesci[1]==1 && postil>0){
    apri(servo[0],ap);
  }
  else {
    if (entraesci[0]==1 && entraesci[1]==0 && postil>0){
      sbarraaperta[0]=true;        
    }
    else {
      if (entraesci[0]==1 && entraesci[1]==1){
        if (sbarraaperta[0] && servo[0].read()==ap){
          postil--;
        }       
        sbarraaperta[0]=false;
        chiudi(servo[0],ch);
      }  
      else {
        if (sbarraaperta[0] && servo[0].read()==ap){
          postil--;
        }
        sbarraaperta[0]=false;
      }
    }
  }

  //Uscita parcheggio
  if (entraesci[2]==0 && entraesci[3]==1 && postil<9){
    apri(servo[1],ap);
  } 
  else {
    if (entraesci[2]==1 && entraesci[3]==0 && postil<9){
      sbarraaperta[1]=true;     
    }
    else {
      if (entraesci[2]==1 && entraesci[3]==1){        
        if (sbarraaperta[1] && servo[1].read()==ap){
          postil++;
        } 
        chiudi(servo[1],ch); 
        sbarraaperta[1]=false;             
      }
      else { 
        if (sbarraaperta[1] && servo[1].read()==ap){
          postil++;
        }
        sbarraaperta[1]=false;
      }
    }     
  }   

  //Accensione Led libero occupato
  if (postil==0){
    digitalWrite(led[2],LOW);
    digitalWrite(led[0],HIGH);
  } else {
      digitalWrite(led[2],HIGH);
     digitalWrite(led[0],LOW);
  }
  //Monitor seriale
  /*String outsensori[4]={"Ingresso"," -"," Uscita"," -"};
  for (int i=0; i<4; i++){
    Serial.print(outsensori[i]+" ");
    Serial.print(entraesci[i]);   
  }*/
  Serial.println(postil);
} 

//Funzioni
// apertura sbarra parcheggio per l'ingresso e l'uscita
void apri(Servo s ,int x){
  s.write(x);
}
// chiusura sbarra parcheggio per l'ingresso e l'uscita
void chiudi(Servo s ,int x){
  s.write(x);
}
// visualizza i posti disponibili sul display
void posti(int d7s[7], int dis[10][7], int n){
  for (int i=0;i<7;i++){
    digitalWrite(d7s[i], dis[n][i]);
  }
}