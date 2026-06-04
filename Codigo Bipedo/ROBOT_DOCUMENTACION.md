# 🤖 Bípedo STM32 — Documentación Completa del Proyecto

## 📋 Contexto del proyecto

Robot bípedo controlado con STM32 que aprende a caminar hacia adelante. Estructura impresa en PLA con rodillas estilo flamingo (se doblan hacia atrás). Se controla via PCA9685 con 10 servos MG995. El proyecto está en desarrollo, ya logramos:
- Paso lateral funcional
- Paso adelante con pierna IZQ funcional
- Equilibrio sobre una pierna funcional
- Paso adelante con pierna DER en progreso

---

## 📦 Hardware

| Componente | Detalle |
|---|---|
| Microcontrolador | STM32 Nucleo F411RE (Cortex-M4, ST-Link integrado) |
| Driver de servos | PCA9685 (I2C, 16 canales PWM, 50Hz) |
| Servos | 10x MG995 (analógicos, 5V) |
| Alimentación servos | Fuente externa 5V / 5A |
| Estructura | PLA impresa, bípedo tipo flamingo |

## 🔌 Conexiones

```
Nucleo F411RE          PCA9685
─────────────          ────────
PB8 (D15)         →    SCL
PB9 (D14)         →    SDA
3.3V              →    VCC (lógica)
GND               →    GND (común con fuente)

Fuente externa 5V/5A →  V+ (servos)
                    →   GND (común)
```

⚠️ **CRÍTICO:** GND común entre Nucleo, PCA9685 y fuente externa es obligatorio.

---

## 🗺️ Mapeo de canales (cableado REAL)

| Canal | Función | Neutral |
|-------|---------|---------|
| 0 | Cadera lateral IZQ (roll de cadera) | 130 |
| 1 | Cadera flexión IZQ (forward/back) | 145 |
| 2 | Rodilla IZQ | 90 |
| 3 | Tobillo extensión IZQ (pitch del pie) | 130 |
| 4 | Tobillo lateral IZQ (roll del pie) | 130 |
| 5 | Cadera lateral DER (roll de cadera) | 70 |
| 6 | Cadera flexión DER (forward/back) | 45 |
| 7 | Rodilla DER | 75 |
| 8 | Tobillo extensión DER (pitch del pie) | 70 |
| 9 | Tobillo lateral DER (roll del pie) | 65 |

⚠️ **OJO:** En la tabla original de la usuaria, canal 3 era "lateral" y canal 4 era "extensión". El cableado REAL es al revés. Lo mismo para canal 8 y 9 (lados DER).

---

## 🧭 Lógica de direcciones (mirror logic)

- **Convención:** Los servos del lado IZQ y DER están físicamente espejados
- **Regla mirror:** Para mismo efecto físico, se usan signos opuestos
  - Ejemplo: canal 5 (DER) +30° inclina a derecha → canal 0 (IZQ) -30° inclina a izquierda
- **Rodillas tipo flamingo:** se doblan hacia ATRÁS (digitígrado), no como humanos

### Direcciones validadas por experimentación:

| Canal | Direction "forward/extender" | Direction "doblar" |
|-------|-----------|-----------|
| Canal 1 (cadera flex IZQ) | DOWN (hacia 0) | UP (hacia 180) |
| Canal 6 (cadera flex DER) | UP (hacia 180) | DOWN (hacia 0) |
| Canal 2 (rodilla IZQ) | UP (>90) extiende, DOWN (<90) dobla | - |
| Canal 7 (rodilla DER) | DOWN (<75) extiende, UP (>75) dobla | - |
| Canal 3 (tobillo ext IZQ) | UP (>130) extiende foot pitch | - |
| Canal 8 (tobillo ext DER) | DOWN (<70) extiende foot pitch | - |
| Canal 5 (cadera lat DER) | UP (>70) inclina cuerpo a DER | - |
| Canal 0 (cadera lat IZQ) | DOWN (<130) inclina cuerpo a IZQ | - |
| Canal 9 (tobillo lat DER) | UP (>65) inclina cuerpo a DER | - |
| Canal 4 (tobillo lat IZQ) | DOWN (<130) inclina cuerpo a IZQ | - |

---

## 🛠️ Toolchain / Software

- **IDE:** VS Code (NO PlatformIO - código bare-metal con Make)
- **Compilador:** arm-none-eabi-gcc (mingw-w64-x86_64-arm-none-eabi)
- **Build system:** Makefile manual
- **Flags:** `-nostdlib` (sin libc estándar, requiere implementaciones propias como memcpy)
- **Comandos:**
  - `make clean` — limpia binarios
  - `make` — compila
  - `make flash` — sube al Nucleo via OpenOCD/ST-Link

⚠️ **Nota:** Como usa `-nostdlib`, NO tiene `memcpy` ni otras funciones de string.h. Se implementa propia en `main.c`.

---

## 📁 Estructura del proyecto

Ubicación: `C:\Users\newsu\Downloads\servo_test\`

```
servo_test/
├── main.c              ← Lógica del robot (donde editamos)
├── servo.c / servo.h   ← Driver alto nivel de servos
├── pca9685.c / .h      ← Driver del PCA9685
├── i2c.c / i2c.h       ← Driver I2C
├── timer.c / timer.h   ← Timers para delays
├── tim_driver.c / .h   ← Driver de timer hardware
├── GPIO_stm32.c / .h   ← Init de GPIOs
├── startup.c           ← Startup code (vector table)
├── stm32f4.ld          ← Linker script
└── Makefile            ← Build system
```

## 🧠 Funciones disponibles

### Del driver (no tocar):
- `gpio_init()`, `timer_init()`, `i2c_init()`, `pca9685_init()` — inits en `main()`
- `servo_set_angle(canal, angulo)` — manda servo a ángulo (movimiento rápido)
- `timer_delay_ms(ms)` — delay bloqueante

### Implementadas en `main.c`:
- `memcpy(dest, src, n)` — implementación propia (por -nostdlib)
- `mover_suave(ServoMove moves[], int count, int duration_ms)` — interpola múltiples servos en paralelo durante `duration_ms`. **70% velocity** con 2000ms para movimientos típicos.

### Estructura ServoMove:
```c
typedef struct {
    int canal;
    int target;
} ServoMove;
```

### Variable global:
```c
int current_angle[10] = {130, 145, 90, 130, 130, 70, 45, 75, 70, 65};
```
Trackea posición actual de cada servo. La actualiza `mover_suave()`.

---

## 🚶 Secuencia funcional del paso ADELANTE

### **VERTICAL INICIAL** — posición de partida (1.5s)
Todos los servos en su neutral.

### **FASE 1: Equilibrio sobre pierna DER** (2s suave)
**Concepto:** Cargar peso a la derecha extendiendo IZQ + inclinando a DER.
```c
ServoMove fase1[] = {
    {2, 140},   // Rodilla IZQ extendida (empuja cuerpo arriba)
    {3, 150},   // Tobillo ext IZQ extendido
    {8, 130},   // Tobillo ext DER → vertical (estable)
    {5, 100},   // Cadera lat DER → inclina cuerpo a DER
    {9,  85}    // Tobillo lat DER → inclina cuerpo a DER
};
mover_suave(fase1, 5, 2000);
```

### **FASE 2: Paso pierna IZQ adelante** (2s suave)
**Concepto:** IZQ avanza al MAX. DER se extiende para empujar.
```c
ServoMove fase2[] = {
    {2, 110},   // Rodilla IZQ dobla menos
    {1,   0},   // Cadera flex IZQ MAX adelante (límite servo)
    {3, 180},   // Tobillo ext IZQ MAX
    {7, 120},   // Rodilla DER extendida
    {6,  90},   // Cadera flex DER extendida
    {5,  70},   // Cadera lat DER → neutral
    {0, 130}    // Cadera lat IZQ → neutral
};
mover_suave(fase2, 7, 2000);
```

### **FASE 3: Equilibrio sobre pierna IZQ** (2s suave)
**Concepto:** Empezar a transferir peso a IZQ. NO TOCAR canal 1, 2, 3 (la IZQ se queda donde quedó).
```c
ServoMove fase3[] = {
    {7, 150},   // Rodilla DER MUY extendida (empuja cuerpo arriba derecho)
    {8, 150},   // Tobillo ext DER MAS extendido
    {0, 100},   // Cadera lat IZQ → inclina a IZQ (mirror canal 5)
    {4, 110}    // Tobillo lat IZQ → inclina a IZQ (mirror canal 9)
};
mover_suave(fase3, 4, 2000);
```

### **FASE 3.5: Transferencia COMPLETA del peso a IZQ** (1.5s suave)
**Concepto:** Sin esto, el paso DER desliza. Liberar tilt DER + maximizar tilt IZQ.
```c
ServoMove fase3_5[] = {
    {9,  45},   // Tobillo lat DER libera tilt (era 85, invertido)
    {0,  80},   // Cadera lat IZQ MÁS tilt
    {4,  90},   // Tobillo lat IZQ MÁS tilt
    {8, 170}    // Tobillo ext DER al MAX (empuja al máximo)
};
mover_suave(fase3_5, 4, 1500);
```

### **FASE 4: Paso pierna DER adelante** (2s suave)
**Concepto:** DER avanza moderado (sin lift exagerado para no desestabilizar). IZQ se acomoda como apoyo.
```c
ServoMove fase4[] = {
    {7,  70},   // Rodilla DER casi neutral (pie cerca del suelo)
    {6, 110},   // Cadera flex DER moderado adelante
    {8,  60},   // Tobillo ext DER cerca de neutral (pie plano)
    {2,  45},   // Rodilla IZQ extendida (apoyo)
    {1, 100},   // Cadera flex IZQ extendida (apoyo)
    {0, 130},   // Cadera lat IZQ → neutral
    {5,  70}    // Cadera lat DER → neutral
};
mover_suave(fase4, 7, 2000);
```

### **FASE 5: Regreso a vertical** (2s suave)
Todos los servos a su posición neutral inicial.

---

## ⚙️ Principios físicos descubiertos

1. **🔑 Transferir peso ANTES de mover** — Sin esto, la pierna que se mueve desliza y no avanza realmente.
2. **🔑 Inclinar cuerpo lateralmente** — Caderas y tobillos laterales (0,5 y 4,9) son críticos para mover el centro de gravedad.
3. **🔑 Extender pierna de apoyo** — La extensión empuja el cuerpo hacia arriba del lado opuesto, ayudando al traslado de peso.
4. **🔑 Cadera flex en extremos (0 o 180)** — Son los swings máximos del servo.
5. **🔑 Rodilla menos doblada = pie más cerca del piso** — Para steps con poco lift sin desestabilizar.
6. **🔑 Mirror = signos opuestos** — Lado IZQ y DER están físicamente espejados.
7. **🔑 Cadera flex sola no puede levantar la pierna** — La gravedad gana. Por eso extendemos la otra pierna para descargar peso.
8. **🔑 Tipo flamingo** — Las rodillas se doblan hacia ATRÁS, no como humanos.

---

## 🐛 Problemas conocidos del hardware

1. **MG995 chinos baratos:**
   - Engranajes plásticos se rompen con cargas de stall
   - Potenciómetros drift causa oscilaciones
   - Voltaje de trabajo límite: 4.8-6V

2. **Drift de servos de extensión (canal 3 y 8):**
   - A veces oscilan buscando posición
   - Mecánico: si los ayudas con el dedo se quedan quietos
   - Síntoma de torque insuficiente para la carga

3. **Torque insuficiente para lift de cadera flex:**
   - Canal 1 y canal 6 no pueden levantar la pierna contra su propio peso
   - **Solución que funciona:** extender la pierna de APOYO para descargar peso de la que se mueve

4. **Fuente 5V/5A está al límite:**
   - Un MG995 en stall pide ~2.5A
   - Si varios servos stallean simultáneamente, voltaje cae y todos pierden fuerza
   - Recomendación futura: fuente de 5V/10A

---

## ❓ Cómo preguntar en otro chat

Cuando preguntes en otro chat, pasa este documento y especifica:
- Cuál es el estado actual del paso que estás trabajando
- Cuál motor o fase específica quieres ajustar
- Qué problema mecánico estás viendo (lift, desliza, se cae, etc.)

Ejemplo de prompt:
> "Tengo un bípedo STM32 con 10 servos MG995. Adjunto la documentación completa del proyecto. Actualmente estoy en FASE 4 del paso adelante con la pierna DER, y necesito que avance más sin desestabilizar. ¿Cómo le ajusto los ángulos del canal 6 y 7?"

---

## 📜 main.c actual completo

Ver archivo `C:\Users\newsu\Downloads\servo_test\main.c` para el código actual.

Estructura:
- Implementación propia de `memcpy()`
- Variable global `current_angle[10]`
- Struct `ServoMove`
- Función `mover_suave(moves, count, duration_ms)`
- `main()` con secuencia: Vertical → FASE 1 → FASE 2 → FASE 3 → FASE 3.5 → FASE 4 → FASE 5 → while(1){}
