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

#ifndef MentorBitLDR_h
#define MentorBitLDR_h

#include <Arduino.h>
#include <MentorPort.h>

class MentorBitLDR : public MentorPort
{

    public: 

        MentorBitLDR(uint8_t analog_pin_ldr = 0, uint8_t digital_pin_ldr = 0);

        void configPort(const Port& port) override;

        bool lecturaDigital() const;
        bool esDeNoche(uint16_t umbral = 500) const;
        bool esDeDia(uint16_t umbral = 500) const;
        uint8_t lecturaPorcentaje() const;
        uint16_t lecturaAnalogica() const;

    private:

        Port _port;

};

#endif
