#ifndef __ESCPOS_CHAR_FILTER_H
#define __ESCPOS_CHAR_FILTER_H

#include <stdint.h>

typedef enum
{
    ESCPOS_CHAR_FILTER_STATUS_OK = 0,              // 本批输入处理成功
    ESCPOS_CHAR_FILTER_STATUS_INVALID_ARGUMENT,    // 指针或长度参数无效
    ESCPOS_CHAR_FILTER_STATUS_OUTPUT_FULL,         // 输出缓冲区容量不足
    ESCPOS_CHAR_FILTER_STATUS_EVENT_FULL,          // Job边界事件缓冲区容量不足
    ESCPOS_CHAR_FILTER_STATUS_UNSUPPORTED_COMMAND, // 遇到命令表中没有的命令
    ESCPOS_CHAR_FILTER_STATUS_STATE_ERROR          // 状态机已经处于错误状态
} EscPosCharFilterStatusTypeDef;

typedef enum
{
    ESCPOS_CHAR_FILTER_EVENT_NONE = 0, // 当前命令不产生应用层事件
    ESCPOS_CHAR_FILTER_EVENT_JOB_START,// APD打印任务开始，应清理上一任务残留
    ESCPOS_CHAR_FILTER_EVENT_JOB_END   // APD打印任务结束，应提交最后一行
} EscPosCharFilterEventTypeDef; // 过滤器向上层报告的打印任务边界

typedef struct
{
    uint16_t output_offset;                  // 事件发生前已经输出的字符字节数
    EscPosCharFilterEventTypeDef type;       // 当前事件类型
} EscPosCharFilterEventType; // 保持事件与过滤后字符相对顺序的记录

typedef enum
{
    ESCPOS_CHAR_FILTER_TEXT = 0,                  // 普通字符流：输出字符，识别命令前缀
    ESCPOS_CHAR_FILTER_WAIT_OPCODE,               // 已收到命令前缀，等待命令码
    ESCPOS_CHAR_FILTER_WAIT_GS_PAREN_FUNCTION,    // 已收到GS (，等待功能码
    ESCPOS_CHAR_FILTER_WAIT_VARIABLE_LENGTH_LOW,  // 等待变长命令数据长度低字节pL
    ESCPOS_CHAR_FILTER_WAIT_VARIABLE_LENGTH_HIGH, // 等待变长命令数据长度高字节pH
    ESCPOS_CHAR_FILTER_SKIP_PARAMETERS,           // 正在跳过已识别命令的参数或变长数据
    ESCPOS_CHAR_FILTER_ERROR                      // 遇到未知命令，需要Reset后才能继续
} EscPosCharFilterStateTypeDef;

typedef struct
{
    EscPosCharFilterStateTypeDef state; // 当前解析状态
    uint16_t remaining_parameter_count; // 当前命令还需要跳过的参数字节数
    uint16_t last_horizontal_position;  // 最近一个ESC $给出的字符起始横坐标，单位为dot
    uint16_t line_origin_position;       // 首个文本行的左侧基准坐标，缩进相对它计算
    uint8_t command_prefix;              // 当前命令前缀，例如ESC、GS、FS或DLE
    uint8_t command_opcode;              // 当前固定长度命令的命令码
    uint8_t command_parameters[2];       // 当前命令前两个参数，用于解释ESC $和ESC J
    uint8_t command_parameter_index;     // 已保存的固定长度命令参数数量
    uint8_t unsupported_prefix;          // 最近一次未知命令的前缀
    uint8_t unsupported_opcode;          // 最近一次未知命令的命令码
    uint8_t horizontal_position_valid;   // 0=尚无字符横坐标，1=横坐标可用于间距计算
    uint8_t line_origin_valid;            // 0=尚无行起点，1=line_origin_position有效
    uint8_t text_started;                 // 0=尚未输出文本，1=已经输出过文本字符
    uint8_t previous_character_width;     // 上一个字符宽度：ASCII为17 dot，中文为34 dot
    uint8_t multibyte_remaining;          // GB18030字符状态：0=起点，1=等第二字节，2=等第三字节，3=等第四字节
    uint8_t pending_line_break;           // 0=无，1=下个字符前输出CRLF
    uint8_t pending_space_count;          // 下个字符前需要补出的ASCII空格数
} EscPosCharFilterTypeDef;

void EscPosCharFilter_Init(EscPosCharFilterTypeDef *filter);
void EscPosCharFilter_Reset(EscPosCharFilterTypeDef *filter);
EscPosCharFilterStatusTypeDef EscPosCharFilter_Process(EscPosCharFilterTypeDef *filter, const uint8_t *input, uint16_t input_length, uint8_t *output, uint16_t output_capacity, uint16_t *output_length, EscPosCharFilterEventType *events, uint16_t event_capacity, uint16_t *event_count);

#endif
