//--------------------------------INTERNET DAS COISAS - PROFº LUCAS FELFOLDI------------------------------------
/*
AUTOR       : SABRINA MATOS ALMEIDA
TURMA       : 4DEVMA T2

AULA        : ANALOGICAS
PROJETO     : LEITURA DE ENTRADAS ANALÓGICAS E ESCRITA DE SAÍDAS PWM
VERSÃO      : 1.0
DATA        : 23/02/2026
OBSERVAÇÕES: ESSE PROGRAMA FAZ A LEITURA DE UM SENSOR DE LUMINOSIDADE LDR(LIGHT DEPENDENT RESISTOR) E FAZ ACIONAMENTO DE UM LED DE MANEIRA 
PROPORCIONAL USANDO A TECNICA DO PWM(PULSE WIDTH MODULATION)


: 

*/
//_____________________________________________________________________________________________________________


// INCLUI BIBLIOTECAS------------------------------------------------------------------------------------------
#include <Arduino.h>              // Inclui bibliotecas de compatibilidade de funções do Arduino


//_____________________________________________________________________________________________________________

// DEFINE PINOS DO HARDWARE------------------------------------------------------------------------------------
//Saidas Digitais (LEDs)
#define LED_1   19
#define LED_2   18
#define LED_3   5
#define LED_4   4
#define LED_5   2

//Entradas Digitais (Botões)
#define BT_1    35
#define BT_2    32
#define BT_3    27
#define BT_4    25
#define BT_5    26

//Entradas Analógicas (Sensores)
#define POT     33
#define LDR     34

//Outras Definções de Hardware

//_____________________________________________________________________________________________________________


//DECLARA VARIÁVEIS E CONSTANTES -----------------------------------------------------------------------------

bool BT_1_ST=0; 
bool BT_2_ST=0; 
bool BT_3_ST=0; 
bool BT_4_ST=0; 
bool BT_5_ST=0; 

//Cria variaveis de estado ANALÓGICAS
int POT_ST=0;
int LDR_ST=0;

const int frequencia=5000; //5kHz
const int canal=0; // 0-15
const int resolucao=12;  //12bits (0-4095)


//_____________________________________________________________________________________________________________


// INICIALIZA OBJETOS ----------------------------------------------------------------------------------------


//_____________________________________________________________________________________________________________


// DECLARA FUNÇÕES -------------------------------------------------------------------------------------------
void Envia_USB();

//_____________________________________________________________________________________________________________







//CONFIGURAÇÃO DO SISTEMA -------------------------------------------------------------------------------------
void setup() 
{ 
  //Inicia comunicação serial USB 9600 bps por segundo (baudrate)
    Serial.begin(9600);
    
    
  //Configura LEDS como saídas (OUTPUT)
    pinMode(LED_1, OUTPUT);
    pinMode(LED_2, OUTPUT);
   // pinMode(LED_3, OUTPUT); 
    pinMode(LED_4, OUTPUT);
    pinMode(LED_5, OUTPUT);
  
  //Configura BOTÕES como entradas (INPUT)
    pinMode(BT_1, INPUT);
    pinMode(BT_2, INPUT);
    pinMode(BT_3, INPUT);
    pinMode(BT_4, INPUT);
    pinMode(BT_5, INPUT);

    // Insira outras inicializações aqui

  //Desliga os LEDs no início do programa
    digitalWrite(LED_1, LOW);
    digitalWrite(LED_2, LOW); 
    //digitalWrite(LED_3, LOW);
    digitalWrite(LED_4, LOW);
    digitalWrite(LED_5, LOW);


    ledcSetup(canal, frequencia, resolucao); // Configura o canal 0 de PWM, frequência e resolução
    ledcAttachPin(LED_3, 0); // Anexa o pino do LED 3 ao canal 0 de PWM
}
//_____________________________________________________________________________________________________________





//LAÇO PRINCIPAL ----------------------------------------------------------------------------------------------
void loop() 
{
// Escreva seu código principal aqui

//LEITURA DAS ENTRADAS
  BT_1_ST = digitalRead(BT_1);
  BT_2_ST = digitalRead(BT_2);
  BT_3_ST = digitalRead(BT_3);
  BT_4_ST = digitalRead(BT_4);
  BT_5_ST = digitalRead(BT_5);

  POT_ST = analogRead(POT);
  LDR_ST = analogRead(LDR);

//PROCESSAMENTO DAS INFORMAÇÕES (CALCULOS, CONDIÇÕES, ETC)
int brilho =LDR_ST; // Pega o valor bruto do LDR  e armazena na variavel brilho.
LDR_ST = map(LDR_ST, 0, 3800, 0, 100);




//ACIONAMENTO DAS SAÍDAS
ledcWrite(canal,brilho); //Aciona o Canal 0(LED_3) com intensidade de 0 a 4095
//Envia_USB();
 // Converte o valor do LDR para a faixa de PWM (0-100) REGRA DE TRÊS:TRANSFORMA 0 A 4095 EM 0 A 100

}
//_____________________________________________________________________________________________________________

void Envia_USB()
{
  Serial.println("______________________________________________");
  Serial.print("BT_1: ");
  Serial.println(BT_1_ST);

  Serial.print(" BT_2: ");
  Serial.println(BT_2_ST);

  Serial.print(" BT_3: ");
  Serial.println(BT_3_ST);

  Serial.print(" BT_4: ");
  Serial.println(BT_4_ST);

  Serial.print(" BT_5: ");
  Serial.println(BT_5_ST);

  Serial.print("POT: ");
  Serial.println(POT_ST);

  Serial.print(" LDR: ");
  Serial.println(LDR_ST);

  Serial.println("______________________________________________");

  delay(1000); // Aguarda 1 segundo antes de enviar a próxima leitura
}