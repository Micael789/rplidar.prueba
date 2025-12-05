#include <Servo.h>

Servo miServo;  // Crea el objeto servo

// Definir pines
const int PIN_SERVO = 9;

// Especificaciones del servomotor (engranajes metálicos)
// Voltaje: 4.8V - 7.2V (5V recomendado)
// Torque: 9.4-11 kgf·cm
// Velocidad: 0.20 seg/60° (a 4.8V) / 0.16 seg/60° (a 6V)
// Ángulo: ~180°

// Posiciones (rango limitado: 10° a 120°)
const int POS_ARRIBA = 120;  // Posición máxima (120°)
const int POS_ABAJO = 20;    // Posición mínima (20°)
const int INCREMENTO = 15;    // Movimiento de 5 en 5 grados
int posicionActual = 90;     // Posición inicial (90°)

// Configuración de pulsos PWM para mayor precisión
const int PULSE_MIN = 544;   // Pulso mínimo en microsegundos (0°)
const int PULSE_MAX = 2400;  // Pulso máximo en microsegundos (180°)

// Control de temporizador
unsigned long tiempoAnterior = 0;
const unsigned long INTERVALO = 2000;  // Intervalo en milisegundos entre cada movimiento (2 segundos)
bool subiendo = true;  // Dirección del movimiento

void setup() {
  // Inicializar servo con rango de pulso específico
  miServo.attach(PIN_SERVO, PULSE_MIN, PULSE_MAX);
  miServo.write(posicionActual);
  delay(500);  // Tiempo para que el servo alcance la posición inicial
 
  // Inicializar comunicación serial para debug
  Serial.begin(9600);
  Serial.println("=== Sistema de Control Servomotor Automático ===");
  Serial.println("Modelo: Engranajes metálicos");
  Serial.println("Torque: 9.4-11 kgf·cm");
  Serial.println("Alimentación: 5V recomendado");
  Serial.println("Rango de movimiento: 10° a 120°");
  Serial.print("Incremento: ");
  Serial.print(INCREMENTO);
  Serial.println("° por paso");
  Serial.print("Intervalo entre pasos: ");
  Serial.print(INTERVALO);
  Serial.println(" ms");
  Serial.println("==============================================");
  Serial.println();
  Serial.println("Iniciando movimiento automático...");
}

void loop() {
  unsigned long tiempoActual = millis();
 
  // Verificar si ha pasado el intervalo de tiempo
  if (tiempoActual - tiempoAnterior >= INTERVALO) {
    tiempoAnterior = tiempoActual;  // Actualizar el tiempo
   
    // Mover el servo según la dirección
    if (subiendo) {
      posicionActual += INCREMENTO;
     
      // Verificar si llegó al límite superior
      if (posicionActual >= POS_ARRIBA) {
        posicionActual = POS_ARRIBA;
        subiendo = false;  // Cambiar dirección
        Serial.println("✓ Llegó a 120° - Cambiando dirección a BAJAR");
      }
    } else {
      posicionActual -= INCREMENTO;
     
      // Verificar si llegó al límite inferior
      if (posicionActual <= POS_ABAJO) {
        posicionActual = POS_ABAJO;
        subiendo = true;  // Cambiar dirección
        Serial.println("✓ Llegó a 10° - Cambiando dirección a SUBIR");
      }
    }
   
    // Mover el servo a la nueva posición
    miServo.write(posicionActual);
   
    // Mostrar posición actual (cada 10 grados para no saturar el serial)
    if (posicionActual % 10 == 0) {
      Serial.print(subiendo ? "↑ " : "↓ ");
      Serial.print("Posición: ");
      Serial.print(posicionActual);
      Serial.println("°");
    }
  }
}