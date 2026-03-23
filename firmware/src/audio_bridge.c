#include "bl808_i2s.h"
#include "bl808_dma.h"

// 缓冲区大小计算：16KHz采样率 * 16位(2字节) * 0.2秒 = 6400 字节
#define RECORD_BUFFER_SIZE 6400

uint8_t record_buf[RECORD_BUFFER_SIZE];

void glass_audio_init() {
    // 校验点：检查你的硬件引脚是否与代码一致
    // GPIO 2: BCLK, GPIO 3: FS, GPIO 4: DI
    GLB_GPIO_Func_Init(GPIO_PIN_2, GLB_GPIO_FUNC_I2S);
    GLB_GPIO_Func_Init(GPIO_PIN_3, GLB_GPIO_FUNC_I2S);
    GLB_GPIO_Func_Init(GPIO_PIN_4, GLB_GPIO_FUNC_I2S);

    I2S_CFG_Type i2s_cfg = {
        .mode = I2S_MODE_MASTER,
        .data_format = I2S_DATA_FORMAT_16BIT,
        .standard = I2S_STANDARD_PHILIPS,
    };
    I2S_Init(I2S0_ID, &i2s_cfg);

    // 校验点：DMA 必须配置为循环模式，以实现连续录音
    DMA_Channel_Cfg_Type dma_cfg = {
        .src_addr = I2S0_BASE + I2S_FIFO_RDATA_OFFSET,
        .dst_addr = (uint32_t)record_buf,
        .trans_size = RECORD_BUFFER_SIZE,
        .src_trans_width = DMA_TRANS_WIDTH_16BIT,
        .dst_trans_width = DMA_TRANS_WIDTH_16BIT,
        .dst_addr_inc = ENABLE,
        .src_burst_size = DMA_BURST_SIZE_4,
    };
    DMA_Channel_Init(DMA0_CH0, &dma_cfg);

    I2S_Enable(I2S0_ID, I2S_ROLE_RX);
    DMA_Channel_Enable(DMA0_CH0);
}
