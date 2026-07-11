#include "utils/ring_buf.h"

void ring_buf_init(RingBuf *rb, u8 *buf, u8 size)
{
    rb->buf = buf;
    rb->head = 0;
    rb->tail = 0;
    rb->size = size;
}

bool ring_buf_push(RingBuf *rb, u8 data)
{
    if (ring_buf_is_full(rb))
        return 0;
    rb->buf[rb->head] = data;
    rb->head = (rb->head + 1) % rb->size;
    return 1;
}

bool ring_buf_pop(RingBuf *rb, u8 *out)
{
    if (ring_buf_is_empty(rb))
        return 0;
    *out = rb->buf[rb->tail];
    rb->tail = (rb->tail + 1) % rb->size;
    return 1;
}

bool ring_buf_is_empty(const RingBuf *rb)
{
    return rb->head == rb->tail;
}

bool ring_buf_is_full(const RingBuf *rb)
{
    return (rb->head + 1) % rb->size == rb->tail;
}

u8 ring_buf_count(const RingBuf *rb)
{
    return (rb->head - rb->tail + rb->size) % rb->size;
}
