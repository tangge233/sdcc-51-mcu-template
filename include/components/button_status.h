#ifndef BUTTON_STATUS_H
#define BUTTON_STATUS_H

typedef enum ButtonStatus
{
    IDLE,
    PRESSING,
    PRESSED,
    HOLD
} ButtonStatus;

void button_status_update(ButtonStatus *status, unsigned char idx, bool is_pressed);
bool inline button_status_check(ButtonStatus *status, unsigned char idx, ButtonStatus wanted);

#endif