#include "components/ir.h"

#define LEADER_MIN 11000
#define LEADER_MAX 16000
#define BIT0_MIN 700
#define BIT0_MAX 1500
#define BIT1_MIN 1700
#define BIT1_MAX 3000
#define REPEAT_MIN 9000
#define REPEAT_MAX 13000
#define DEBOUNCE 400

static u8 ir_state;
static u32 ir_data;
static u8 ir_bit_cnt;
u8 ir_addr;
u8 ir_cmd;
u8 ir_new;

static u8 rev_byte(u8 b)
{
    b = (b & 0xF0) >> 4 | (b & 0x0F) << 4;
    b = (b & 0xCC) >> 2 | (b & 0x33) << 2;
    b = (b & 0xAA) >> 1 | (b & 0x55) << 1;
    return b;
}

void ir_init(void)
{
    TMOD &= 0xF0;
    TMOD |= 0x01;
    TH0 = 0;
    TL0 = 0;
    TR0 = 1;

    IT0 = 1;
    EX0 = 1;
    EA = 1;

    ir_state = 0;
    ir_data = 0;
    ir_bit_cnt = 0;
    ir_addr = 0;
    ir_cmd = 0;
    ir_new = 0;
}

void int0_isr(void) __interrupt(0)
{
    u16 delta = ((u16)TH0 << 8) | TL0;
    TH0 = 0;
    TL0 = 0;

    if (delta < DEBOUNCE)
        return;

    if (ir_state == 0)
    {
        if (delta >= LEADER_MIN && delta <= LEADER_MAX)
        {
            ir_state = 1;
            ir_bit_cnt = 0;
            ir_data = 0;
        }
    }
    else if (ir_state == 1)
    {
        if (delta >= BIT0_MIN && delta <= BIT0_MAX)
        {
            ir_data <<= 1;
            ir_bit_cnt++;
        }
        else if (delta >= BIT1_MIN && delta <= BIT1_MAX)
        {
            ir_data = (ir_data << 1) | 1;
            ir_bit_cnt++;
        }
        else if (delta >= REPEAT_MIN && delta <= REPEAT_MAX)
        {
            ir_state = 0;
        }
        else
        {
            ir_state = 0;
        }

        if (ir_bit_cnt >= 32)
        {
            u8 a = (u8)(ir_data >> 24);
            u8 ai = (u8)(ir_data >> 16);
            u8 c = (u8)(ir_data >> 8);
            u8 ci = (u8)ir_data;

            if ((u8)(a + ai) == 0xFF && (u8)(c + ci) == 0xFF)
            {
                ir_addr = rev_byte(a);
                ir_cmd = rev_byte(c);
                ir_new = 1;
            }
            ir_state = 0;
        }
    }
}
