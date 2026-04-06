#include <RH_ASK.h>
#include <SPI.h> // Not actually used but needed to compile
#include <cstdint>

#define DEBUG 1

constexpr uint16_t RH_SPEED = 2000;
constexpr uint8_t Rx_PIN = 2;
constexpr uint8_t Tx_PIN = 4;

RH_ASK m_radio(RH_SPEED, Rx_PIN, Tx_PIN);


struct JoysticMsg {
  char   side;
  int16_t vrx;
  int16_t vry;
  bool     sw;
};

class Engine {
  constexpr static struct Motor {
    void init() const {
      pinMode(m_forward_pin, OUTPUT);
      pinMode(m_backward_pin, OUTPUT);
      pinMode(m_speed_pin, OUTPUT);
    }

    bool set_forward(const bool is_forward) const {
      digitalWrite(m_forward_pin, is_forward ? HIGH : LOW);
      digitalWrite(m_backward_pin, is_forward ? LOW : HIGH);
      return is_forward;
    }

    uint8_t set_speed(const uint8_t value) const {
      analogWrite(m_speed_pin, value);
      return value;
    };

    uint8_t m_forward_pin;
    uint8_t m_backward_pin;
    uint8_t m_speed_pin;
  }
  MOTOR_L = {3, 5, 9}, MOTOR_R = {6, 7, 10};

public:
  int init() {
    MOTOR_L.init();
    MOTOR_R.init();
    return 0;
  }

  void loop() {
    if (m_target.left_forward != m_current.left_forward) {
      m_current.left_forward =
        MOTOR_L.set_forward(m_target.left_forward);
    }

    if (m_target.right_forward != m_current.right_forward) {
      m_current.right_forward =
        MOTOR_R.set_forward(m_target.right_forward);
    }

    if (m_target.left_speed != m_current.left_speed) {
      m_current.left_speed =
        MOTOR_L.set_speed(m_target.left_speed);
    }

    if (m_target.right_speed != m_current.right_speed) {
      m_current.right_speed =
        MOTOR_R.set_speed(m_target.right_speed);
    }
  }

  void handle_control(JoysticMsg & msg)
  {
    //... implement me
  }

private:
  void set_direction(const Motor motor, const bool is_forward) {
    digitalWrite(motor.m_forward_pin, is_forward ? HIGH : LOW);
    digitalWrite(motor.m_backward_pin, is_forward ? LOW : HIGH);
  }

  void set_speed(const Motor motor, const uint8_t value) {
    analogWrite(motor.m_speed_pin, value);
  }

private:
  struct State {
    bool left_forward = true;
    bool right_forward = true;
    uint8_t left_speed = 0;
    uint8_t right_speed = 0;
  } m_current, m_target;
} m_engine;

void setup() {
  #ifdef DEBUG
  Serial.begin(11520);
  #define LOG(fmt, ...) Serial.printf(fmt, ##__VA_ARGS__);
  #else
  #define LOG(fmt, ...)
  #endif

  if (!m_radio.init()) {
    LOG("Radio initialization failed\n");
  }

  if (!m_engine.init()) {
    LOG("Engine initialization failed\n");
  }

  LOG("Initializetion compete\n");
}

void handle_message(const JoysticMsg & msg)
{
  //int16_t vrx; [-512; 512]
  //int16_t vry; [-512; 512]
  //bool     sw;

}

void radio_loop() {
    // Set buffer to maximum message length allowed by the library
    uint8_t buf[RH_ASK_MAX_MESSAGE_LEN];
    uint8_t buflen = sizeof(buf);
    if (m_radio.recv(buf, &buflen) == 0) {
      return;
    }
    buf[buflen] = '\0';

    //C[0-9]{1}....
    if (buflen < 3 || buf[0] != 'C' || buf[1] < '0' || buf[1] > '9') {
      LOG("Unknown message fromat: %s\n", buf);
      return;
    }

    const uint8_t channel = buf[1] - '10';
    const uint8_t cmd = buf[2];

    //if (channel != RC_CHANNEL) {
    //  LOG("Skip '%c' for channel %d: %s\n", cmd, channel, buf);
    //  return;
    //}

    switch (cmd) {
    case 'R':
    case 'L': {
        //...[LR]{X[+-][0-9]{3}Y[+-][0-9]{3}W[01]}
        JoysticMsg msg;

        msg.side = cmd;

        if (buflen != 17) {
          buf[buflen] = '\0';
          LOG("Unexpected message: %s\n", buf);
          return;
        }

        if (buf[4] != 'X' || buf[5] != '+' || buf[5] != '-') {
          LOG("Unexpected format (waiting for X +/- in the position 5): %s\n", buf);
          return;
        }

        uint8_t s = buf[5] == '+';

        msg.vrx =
          (buf[6] - '0') * 100 * s +
          (buf[7] - '0') * 10 * s +
          (buf[8] - '0') * s;

        if (buf[9] != 'Y' || buf[10] != '+' || buf[10] != '-') {
          LOG("Unexpected format (waiting for Y +/- in the position 10): %s\n", buf);
          return;
        }

        msg.vry =
          (buf[11] - '0') * 100 * s +
          (buf[12] - '0') * 10 * s +
          (buf[13] - '0') * s;

        if (buf[14] != 'W') {
          LOG("Unexpected format (wating switch in the position 14): %s\n", buf);
          return;
        }

        msg.sw = buf[15] == '1';
        LOG("X: %d; Y: %d; SW: %d;\n", msg.vrx, msg.vry, msg.sw);

        m_engine.handle_control(msg);

        break;
      }
    default:
        LOG("Unimplemented message: %s\n", buf);
    }
}

void loop() {


    m_engine.loop();
}
