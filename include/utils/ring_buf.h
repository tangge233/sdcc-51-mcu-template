#ifndef RING_BUF_H
#define RING_BUF_H

#include "utils/types.h"

typedef struct
{
    u8 *buf;
    u8 head;
    u8 tail;
    u8 size;
} RingBuf;

void ring_buf_init(RingBuf *rb, u8 *buf, u8 size);
bool ring_buf_push(RingBuf *rb, u8 data);
bool ring_buf_pop(RingBuf *rb, u8 *out);
bool ring_buf_is_empty(const RingBuf *rb);
bool ring_buf_is_full(const RingBuf *rb);
u8 ring_buf_count(const RingBuf *rb);

#endif
