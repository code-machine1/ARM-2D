#include "beep.h"

// 全局蜂鸣器实例
beep_t sbeep = {
    .beep_work = BEEP_CLOSE,
    .name = "Buzzer",
    .status = BEEP_OFF,
    .counter = 0,
    .cycle_count = 0,
    .phase = 0,
    .current_freq = 0
};

// 设置频率（无源蜂鸣器）
static void beep_set_frequency(uint16_t freq)
{
    if (freq == 0) {
        // 关闭PWM输出
        tmr_channel_enable(BEEP_TMR, BEEP_TMR_CHANNEL, FALSE);
        sbeep.beep_work = BEEP_CLOSE;
        return;
    }
    
    // 限制频率范围
    if (freq < 50) freq = 50;
    if (freq > 5000) freq = 5000;
    
    // 根据您的配置计算定时器参数
    // 定时器时钟 = 120MHz，分频系数1，周期值59999 = 1000Hz基准
    // 要得到其他频率，需要重新计算周期值
    uint32_t period = 240000000 / freq / (1 + 1) - 1; // 120MHz / (分频+1) / 频率 - 1
    uint32_t pulse = period / 2;  // 50%占空比
    
    if (period > 0xFFFF) {
        period = 0xFFFF;
    }
    
    // 设置定时器参数
    BEEP_TMR->pr = period;
    tmr_channel_value_set(BEEP_TMR, BEEP_TMR_CHANNEL, pulse);
    
    sbeep.current_freq = freq;
    
    // 启用PWM输出
    tmr_channel_enable(BEEP_TMR, BEEP_TMR_CHANNEL, TRUE);
    sbeep.beep_work = BEEP_OPEN;
}

// 蜂鸣器处理函数（在20ms中断中调用）
void BeepProc(beep_t *beep)
{
    if (beep->status == BEEP_OFF) {
        beep_set_frequency(0);
        beep->counter = 0;
        beep->phase = 0;
        beep->cycle_count = 0;
        return;
    }
    
    // 对于一直响的状态，不需要计数处理
    if (beep->status != BEEP_ALWAYS) {
        beep->counter++;
    }
    
    switch (beep->status) {
        case BEEP_ALWAYS:   // 一直响：持续发声直到手动停止
            if (beep->counter == 0) { // 第一次进入时启动
                beep_set_frequency(1000);  // 1kHz
                beep->counter = 1; // 标记已启动
            }
            break;
            
        case BEEP_SHORT:    // 短鸣一声：清脆短促
            if (beep->counter == 1) {
                beep_set_frequency(2000);  // 2kHz，高频清脆
            } else if (beep->counter >= 8) { // 160ms
                beep->status = BEEP_OFF;
            }
            break;
            
        case BEEP_LONG:     // 长鸣一声：低沉持续
            if (beep->counter == 1) {
                beep_set_frequency(500);   // 500Hz，低频低沉
            } else if (beep->counter >= 50) { // 1000ms
                beep->status = BEEP_OFF;
            }
            break;
            
        case BEEP_FAST_BEEP: // 急促短鸣：快速高频哔哔声
            if (beep->phase == 0) { // 发声阶段
                if (beep->counter == 1) {
                    beep_set_frequency(3000); // 3kHz，很高频率
                } else if (beep->counter >= 3) { // 60ms发声
                    beep_set_frequency(0);
                    beep->phase = 1;
                    beep->counter = 0;
                }
            } else { // 静音阶段
                if (beep->counter >= 2) { // 40ms静音
                    beep->cycle_count++;
                    beep->phase = 0;
                    beep->counter = 0;
                    
                    if (beep->cycle_count >= 8) { // 循环8次
                        beep->status = BEEP_OFF;
                        beep->cycle_count = 0;
                    }
                }
            }
            break;
            
        case BEEP_SLOW_BEEP: // 缓慢长鸣：缓慢低沉哔哔声
            if (beep->phase == 0) { // 发声阶段
                if (beep->counter == 1) {
                    beep_set_frequency(800); // 800Hz，中低频
                } else if (beep->counter >= 15) { // 300ms发声
                    beep_set_frequency(0);
                    beep->phase = 1;
                    beep->counter = 0;
                }
            } else { // 静音阶段
                if (beep->counter >= 25) { // 500ms静音
                    beep->cycle_count++;
                    beep->phase = 0;
                    beep->counter = 0;
                    
                    if (beep->cycle_count >= 4) { // 循环4次
                        beep->status = BEEP_OFF;
                        beep->cycle_count = 0;
                    }
                }
            }
            break;
            
        case BEEP_SIREN:    // 警笛声：明显的高低频率循环
            {
                // 在500Hz到2500Hz之间扫频
                uint16_t base_freq = 500;
                uint16_t freq_range = 2000; // 2500-500=2000
                uint16_t current_step = beep->counter % 40; // 40步完成一个扫频周期（800ms）
                
                if (current_step < 20) {
                    // 上升阶段：500Hz -> 2500Hz
                    uint16_t freq = base_freq + (current_step * freq_range / 20);
                    beep_set_frequency(freq);
                } else {
                    // 下降阶段：2500Hz -> 500Hz
                    uint16_t freq = base_freq + freq_range - ((current_step - 20) * freq_range / 20);
                    beep_set_frequency(freq);
                }
                
                if (beep->counter >= 120) { // 循环周期2.4秒
                    beep->cycle_count++;
                    beep->counter = 0;
                    
                    if (beep->cycle_count >= 3) { // 循环3次
                        beep->status = BEEP_OFF;
                        beep->cycle_count = 0;
                    }
                }
            }
            break;
            
        case BEEP_AMBULANCE: // 救护车声：明显的高低音交替
            if (beep->phase == 0) { // 高音阶段
                if (beep->counter == 1) {
                    beep_set_frequency(1200); // 中高音
                } else if (beep->counter >= 10) { // 200ms高音
                    beep->phase = 1;
                    beep->counter = 0;
                }
            } else { // 低音阶段
                if (beep->counter == 1) {
                    beep_set_frequency(800);  // 中低音
                } else if (beep->counter >= 10) { // 200ms低音
                    beep->cycle_count++;
                    beep->phase = 0;
                    beep->counter = 0;
                    
                    if (beep->cycle_count >= 6) { // 循环6次
                        beep->status = BEEP_OFF;
                        beep->cycle_count = 0;
                    }
                }
            }
            break;
            
        case BEEP_CONFIRM:  // 确认声：清脆短促
            if (beep->counter == 1) {
                beep_set_frequency(2500); // 高频清脆
            } else if (beep->counter >= 2) { // 40ms
                beep->status = BEEP_OFF;
            }
            break;
            
        case BEEP_ERROR:    // 错误声：低沉长鸣
            if (beep->counter == 1) {
                beep_set_frequency(400);  // 很低频率
            } else if (beep->counter >= 75) { // 1500ms
                beep->status = BEEP_OFF;
            }
            break;
            
        default:
            break;
    }
}

// 设置蜂鸣器状态
void BeepSetStatus(BEEP_STATUS status)
{
    sbeep.status = status;
    sbeep.counter = 0;
    sbeep.cycle_count = 0;
    sbeep.phase = 0;
}