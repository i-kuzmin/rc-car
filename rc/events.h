#pragma once

struct IEventHandler {
    virtual void handle_calibrate_left() = 0;
    virtual void handle_calibrate_right() = 0;
    virtual void handle_throttle_left(int16_t speed) = 0;
    virtual void handle_throttle_right(int16_t speed) = 0;

    //void handle_joystick_left(int16_t x, int16_t y) = 0;
    //void handle_joystick_right(int16_t x, int16_t y) = 0;
};
