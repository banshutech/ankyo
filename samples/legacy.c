/* レガシーなC: リングバッファ（ヘッダーなしで開けます） */
#define BUF_SIZE 256
#define NULL ((void *)0)
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define UART_DR (*(volatile unsigned int *)0x40011004)
#define U32 unsigned int /* define での型エイリアス */

typedef unsigned char u8; /* typedef での型エイリアス */
typedef unsigned int size_type;
typedef struct ring ring_t;
typedef int (*handler_fn)(ring_t *, void *);
typedef enum { ST_IDLE, ST_BUSY = 0x10 } state_t;

struct ring {
    u8 data[BUF_SIZE];
    size_type head, tail;
    state_t state;
    handler_fn on_full;
};

extern void *memcpy(void *dst, const void *src, size_type n);
extern int printf(const char *format, ...);
static ring_t g_ring;

static int ring_put(ring_t *r, const void *src, size_type n)
{
    const u8 *p = (const u8 *)src;
    U32 left = MIN(n, BUF_SIZE - r->head);

    if (r == NULL || r->state == ST_BUSY)
        goto fail;
    memcpy(&r->data[r->head], p, left);
    r->head = (r->head + left) % BUF_SIZE;
    if (r->on_full && r->head == r->tail)
        r->on_full(r, NULL);
    UART_DR = *p;
    return 0;
fail:
    printf("drop %u bytes\n", n);
    return -1;
}

int main(void)
{
    char line[64] = "hello";
    switch (g_ring.state) {
    case ST_IDLE: return ring_put(&g_ring, line, sizeof(line));
    default: return 1;
    }
}
