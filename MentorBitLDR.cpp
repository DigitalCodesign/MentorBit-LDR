/*


          ██████╗    ██╗    ██████╗    ██╗   ████████╗    █████╗    ██╗
          ██╔══██╗   ██║   ██╔════╝    ██║   ╚══██╔══╝   ██╔══██╗   ██║
          ██║  ██║   ██║   ██║  ███╗   ██║      ██║      ███████║   ██║
          ██║  ██║   ██║   ██║   ██║   ██║      ██║      ██╔══██║   ██║
          ██████╔╝   ██║   ╚██████╔╝   ██║      ██║      ██║  ██║   ███████╗
          ╚═════╝    ╚═╝    ╚═════╝    ╚═╝      ╚═╝      ╚═╝  ╚═╝   ╚══════╝

   ██████╗    ██████╗    ██████╗    ███████╗   ███████╗   ██╗    ██████╗    ███╗   ██╗
  ██╔════╝   ██╔═══██╗   ██╔══██╗   ██╔════╝   ██╔════╝   ██║   ██╔════╝    ████╗  ██║
  ██║        ██║   ██║   ██║  ██║   █████╗     ███████╗   ██║   ██║  ███╗   ██╔██╗ ██║
  ██║        ██║   ██║   ██║  ██║   ██╔══╝     ╚════██║   ██║   ██║   ██║   ██║╚██╗██║
  ╚██████╗   ╚██████╔╝   ██████╔╝   ███████╗   ███████║   ██║   ╚██████╔╝   ██║ ╚████║
   ╚═════╝    ╚═════╝    ╚═════╝    ╚══════╝   ╚══════╝   ╚═╝    ╚═════╝    ╚═╝  ╚═══╝


@author Digital Codesign
@version 1.1.0
@date Fecha de creación: Septiembre de 2024
@date Fecha de versión: Mayo de 2026
@see Repositorio: https://github.com/DigitalCodesign/MentorBit-LDR
@brief Descripción: 
    Esta librería está específicamente diseñada para ser utilizada junto con 
    el módulo MentorBit LDR (Sensor de luz). Se ha optimizado para tener en cuenta 
    la topología de hardware del módulo (Vcc -> Potenciómetro -> LDR -> GND), 
    adaptando la lógica matemática para que sea completamente intuitiva para el usuario.
@details Métodos principales:
    - MentorBitLDR       -> Constructor de la clase.
    - lecturaAnalogica   -> Obtiene el valor crudo (0-1023) del sensor.
    - lecturaDigital     -> Obtiene el estado del comparador digital del módulo.
Métodos extendidos y de control (Quality of Life):
    - lecturaPorcentaje  -> Devuelve el nivel de luz en un formato del 0% al 100%.
    - esDeNoche          -> Evalúa mediante un umbral si el ambiente está oscuro.
    - esDeDia            -> Evalúa mediante un umbral si el ambiente está iluminado.

*/

#include "MentorBitLDR.h"

/**
 * @brief Constructor de la clase MentorBitLDR.
 * Asigna los pines por defecto a los que está conectado el módulo físico.
 * @param analog_pin_ldr Pin analógico para leer la intensidad de luz (por defecto 0).
 * @param digital_pin_ldr Pin digital para leer la salida del comparador (por defecto 0).
 */
MentorBitLDR::MentorBitLDR(uint8_t analog_pin_ldr = 0, uint8_t digital_pin_ldr = 0) {

    _port.gpios[0] = analog_pin_ldr;
    _port.gpios[1] = digital_pin_ldr;

}

/**
 * @brief Configura el puerto de hardware asociado al sensor.
 * Define internamente los pines asignados como entradas (INPUT) para garantizar
 * lecturas eléctricas correctas y estables.
 * @param port Estructura constante por referencia con la configuración del puerto.
 */
void MentorBitLDR::configPort(const Port& port) {

    _port.type = port.type;
    _port.location = port.location;
    _port.gpios[0] = port.gpios[0];
    _port.gpios[1] = port.gpios[1];

    pinMode(_port.gpios[0], INPUT);
    pinMode(_port.gpios[1], INPUT);

}

/**
 * @brief Obtiene el estado de la salida digital del módulo.
 * Este valor depende del ajuste físico del potenciómetro integrado en la placa del sensor,
 * el cual actúa como un comparador de umbral de hardware.
 * @return true o false dependiendo del estado lógico del pin digital.
 */
bool MentorBitLDR::lecturaDigital() const {

    return digitalRead(_port.gpios[1]);

}

/**
 * @brief Evalúa si el nivel de luz corresponde a un ambiente nocturno u oscuro.
 * @param umbral Valor analógico crudo a partir del cual se considera de noche (por defecto 500).
 * @return true si el valor analógico supera el umbral (oscuridad), false en caso contrario.
 */
bool MentorBitLDR::esDeNoche(uint16_t umbral) const {

    return lecturaAnalogica() > umbral;

}

/**
 * @brief Evalúa si el nivel de luz corresponde a un ambiente diurno o iluminado.
 * @param umbral Valor analógico crudo por debajo del cual se considera de día (por defecto 500).
 * @return true si el valor analógico es inferior al umbral (luz), false en caso contrario.
 */
bool MentorBitLDR::esDeDia(uint16_t umbral) const {

    return return lecturaAnalogica() < umbral;

}

/**
 * @brief Convierte la lectura analógica a un porcentaje de luminosidad intuitivo.
 * Invierte matemáticamente el comportamiento del hardware para que la lógica 
 * sea natural para el usuario.
 * @return Un valor de 0 a 100, donde 0% es oscuridad total y 100% es luminosidad máxima.
 */
uint8_t MentorBitLDR::lecturaPorcentaje() const {

    uint16_t valor_crudo = analogRead(_port.gpios[0]);
    if (valor_crudo > 1023) valor_crudo = 1023;
    return map(valor_crudo, 0, 1023, 100, 0);

}

/**
 * @brief Obtiene el valor analógico crudo (raw) del divisor de tensión del LDR.
 * Debido a la configuración de hardware (LDR conectado a GND), los valores altos 
 * indican menor cantidad de luz (oscuridad) y los valores bajos indican mayor luz.
 * @return Valor de 10 bits comprendido entre 0 y 1023.
 */
uint16_t MentorBitLDR::lecturaAnalogica() const {

    return analogRead(_port.gpios[0]);

}
