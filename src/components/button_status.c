#include "components/button_status.h"

void button_status_update(ButtonStatus *status, unsigned char idx, bool is_pressed)
{
    if (is_pressed)
    {
        switch (status[idx])
        {
        case IDLE:
        {
            status[idx] = PRESSING;
        }
        break;
        case PRESSING:
        {
            status[idx] = PRESSED;
        }
        break;
        case PRESSED:
        {
            status[idx] = HOLD;
        }
        break;
        }
    }
    else
    {
        status[idx] = IDLE;
    }
}

bool inline button_status_check(ButtonStatus *status, unsigned char idx, ButtonStatus wanted)
{
    return status[idx] == wanted;
}