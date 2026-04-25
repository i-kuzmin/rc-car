#pragma once
#include "log.h"

class Motor {
    static constexpr bool DEBUG = true;
public:

    void set(const bool forward, const uint16_t speed)
    {
        m_target.forward = forward;
        m_target.speed = speed;

        actualize();
    }

    void actualize() {
        if (m_current.forward != m_target.forward) {
            set_is_forward(m_target.forward);
            LOGn(m_target.forward ? "↑" : "↓");
        }
        if (m_current.speed != m_target.speed) {
            set_speed(m_target.speed);
            LOG("V:");
            LOGn(m_target.speed);
        }
    }

    static void setup()
    {
      // Setup PWM for 20KHz
      TCCR1A = 0;
      TCCR1B = 0;
      TCNT1  = 0;

       // Устанавливаем Mode 10 (PWM, Phase Correct)
      // Частота = F_CPU / (2 * Prescaler * TOP)
      // 16 000 000 / (2 * 1 * 400) = 20 000 Гц
      TCCR1A = _BV(COM1A1) | _BV(COM1B1) | _BV(WGM11);
      TCCR1B = _BV(WGM13) | _BV(CS10);
      ICR1 = 400;
    }

    Motor(uint8_t pin1, uint8_t pin2, uint8_t enx)
        : m_pin1(pin1)
          , m_pin2(pin2)
          , m_enx(pin_2_reg(enx))
    {
        pinMode(pin1, OUTPUT);
        pinMode(pin2, OUTPUT);
        pinMode(enx, OUTPUT);

        m_enx = 0;
    }

    private:
    set_speed(const uint16_t value) {
        m_enx = value;
        m_current.speed = value;
    }

    set_is_forward(const bool is_fwd) {
        const auto p1v = is_fwd ? HIGH : LOW;
        const auto p2v = is_fwd ? LOW : HIGH;
        digitalWrite(m_pin1, p1v);
        digitalWrite(m_pin2, p2v);
        m_current.forward = is_fwd;


        //Serial.print(pin_name(m_pin1));
        //Serial.print(": ");
        //Serial.print(p1v);
        //Serial.print("; ");

        //Serial.print(pin_name(m_pin2));
        //Serial.print(": ");
        //Serial.println(p2v);
    }

private:
    static volatile uint16_t & pin_2_reg(const uint8_t pin)
    {
        switch(pin) {
        case 9: return OCR1A;
        case 10: return OCR1B;
        default:
            Serial.print("Unexpected PIN");
            while(true) {
                delay(1000);
            }
            return OCR1B;
        }
    }

    //const char * pin_name(uint8_t pin)
    //{
    //    switch (pin) {
    //    case IN1: return "IN1";
    //    case IN2: return "IN2";
    //    case IN3: return "IN3";
    //    case IN4: return "IN4";
    //    case ENA: return "INA";
    //    case ENB: return "INB";
    //    default: return "?";
    //    }
    //}

private:
    struct State
    {
        bool forward = true;
        uint16_t speed = 0;
    } m_current, m_target;

    const uint8_t m_pin1;
    const uint8_t m_pin2;
    volatile uint16_t & m_enx;
};
