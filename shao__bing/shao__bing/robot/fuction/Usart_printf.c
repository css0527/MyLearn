#include "stdarg.h"
#include "main.h"
#include "usart.h"
#include "bsp_usart.h"
#include <stdio.h>
#include "Usart_printf.h"

void usart_printf(const char *fmt, ...)
{
    uint8_t tx_buf[256]; // 临时缓冲区
    va_list ap;
    uint16_t len;

    va_start(ap, fmt);
    len = vsnprintf((char *)tx_buf, sizeof(tx_buf), fmt, ap); // 使用安全的 vsnprintf
    va_end(ap);

    if (len > sizeof(tx_buf)) {
        len = sizeof(tx_buf); // 限制最大长度
        tx_buf[len - 1] = '\0'; // 确保字符串以 NULL 结尾
    }

    usart1_tx_dma_enable(tx_buf, len); // 通过 DMA 发送数据
}
