#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "escpos_char_filter.h"

/*
- main：离线验证ESC/POS任务事件在跨输入段和同段多任务时保持正确顺序
- 1. 把任务开始命令、GBK字符和任务结束命令拆到三个输入段
- 2. 检查过滤字符、事件类型及事件输出偏移
- 3. 在单段内连续放入两个任务并检查四个边界事件
- 入参：
- 无
- 返回值：
- 0：全部断言通过
- 非0：运行库报告断言失败
*/
int main(void)
{
    static const uint8_t chunk1[] = {0x1BU, 0x3DU};
    static const uint8_t chunk2[] = {0x01U, 0x1BU, 0x24U, 0x00U, 0x00U, 0x41U, 0xC4U};
    static const uint8_t chunk3[] = {0xE3U, 0x1BU, 0x4AU, 0x42U, 0x1BU, 0x24U, 0x00U, 0x00U, 0x42U, 0x1DU, 0x56U, 0x41U, 0x00U};
    static const uint8_t two_jobs[] = {0x1BU, 0x3DU, 0x01U, 0x41U, 0x1DU, 0x56U, 0x41U, 0x00U, 0x1BU, 0x3DU, 0x01U, 0x42U, 0x1DU, 0x56U, 0x41U, 0x00U};
    static const uint8_t expected_chunk2[] = {0x41U, 0xC4U};
    static const uint8_t expected_chunk3[] = {0xE3U, 0x0DU, 0x0AU, 0x42U};
    uint8_t output[64];                         // 当前过滤字符输出缓冲区
    uint16_t output_length;                     // 当前过滤字符长度
    uint16_t event_count;                       // 当前任务边界事件数量
    EscPosCharFilterEventType events[8];        // 当前任务边界及其字符偏移
    EscPosCharFilterTypeDef filter;             // 被测跨段ESC/POS过滤器
    EscPosCharFilterStatusTypeDef status;       // 当前过滤调用返回状态

    EscPosCharFilter_Init(&filter);
    status = EscPosCharFilter_Process(&filter, chunk1, sizeof(chunk1), output, sizeof(output), &output_length, events, 8U, &event_count);
    assert(status == ESCPOS_CHAR_FILTER_STATUS_OK);
    assert(output_length == 0U);
    assert(event_count == 0U);

    status = EscPosCharFilter_Process(&filter, chunk2, sizeof(chunk2), output, sizeof(output), &output_length, events, 8U, &event_count);
    assert(status == ESCPOS_CHAR_FILTER_STATUS_OK);
    assert(output_length == sizeof(expected_chunk2));
    assert(memcmp(output, expected_chunk2, sizeof(expected_chunk2)) == 0);
    assert(event_count == 1U);
    assert(events[0].type == ESCPOS_CHAR_FILTER_EVENT_JOB_START);
    assert(events[0].output_offset == 0U);

    status = EscPosCharFilter_Process(&filter, chunk3, sizeof(chunk3), output, sizeof(output), &output_length, events, 8U, &event_count);
    assert(status == ESCPOS_CHAR_FILTER_STATUS_OK);
    assert(output_length == sizeof(expected_chunk3));
    assert(memcmp(output, expected_chunk3, sizeof(expected_chunk3)) == 0);
    assert(event_count == 1U);
    assert(events[0].type == ESCPOS_CHAR_FILTER_EVENT_JOB_END);
    assert(events[0].output_offset == sizeof(expected_chunk3));

    EscPosCharFilter_Reset(&filter);
    status = EscPosCharFilter_Process(&filter, two_jobs, sizeof(two_jobs), output, sizeof(output), &output_length, events, 8U, &event_count);
    assert(status == ESCPOS_CHAR_FILTER_STATUS_OK);
    assert(output_length == 2U);
    assert(output[0] == 0x41U);
    assert(output[1] == 0x42U);
    assert(event_count == 4U);
    assert(events[0].type == ESCPOS_CHAR_FILTER_EVENT_JOB_START);
    assert(events[0].output_offset == 0U);
    assert(events[1].type == ESCPOS_CHAR_FILTER_EVENT_JOB_END);
    assert(events[1].output_offset == 1U);
    assert(events[2].type == ESCPOS_CHAR_FILTER_EVENT_JOB_START);
    assert(events[2].output_offset == 1U);
    assert(events[3].type == ESCPOS_CHAR_FILTER_EVENT_JOB_END);
    assert(events[3].output_offset == 2U);
    return 0;
}
