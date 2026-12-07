#include "escpos_char_filter.h"

#include <stddef.h>

#define ESCPOS_DLE 0x10U // DLE：Data Link Escape，部分实时命令的前缀
#define ESCPOS_ESC 0x1BU // ESC：Escape，常用ESC/POS命令前缀
#define ESCPOS_FS  0x1CU // FS：File Separator，部分字符集命令前缀
#define ESCPOS_GS  0x1DU // GS：Group Separator，部分扩展命令前缀

#define ESCPOS_GS_PAREN_OPCODE     0x28U // GS (：以pL、pH描述后续数据长度的变长命令
#define ESCPOS_GS_PAREN_FUNCTION_J 0x4AU // GS ( J：当前APD任务使用的打印设置命令

#define ESCPOS_ASCII_CHARACTER_DOTS   17U // 当前APD 11点Device Font的ASCII字符横向步进
#define ESCPOS_CHINESE_CHARACTER_DOTS 34U // 当前APD 11点Device Font的中文字符横向步进
#define ESCPOS_MAX_NORMALIZED_SPACES  48U // 单次坐标间隙最多规范化为空格的数量

typedef struct
{
    uint8_t prefix;           // 命令前缀
    uint8_t opcode;           // 命令码
    uint16_t parameter_count; // 命令码之后固定参数的字节数
} EscPosFixedCommandTypeDef;

// 当前只登记APD_612_T82III真实131字节任务中已经确认的固定长度命令。
// parameter_count只统计命令码之后需要跳过的参数字节数。
static const EscPosFixedCommandTypeDef EscPosFixedCommandTable[] =
{
    {ESCPOS_ESC, 0x3DU, 1U}, // ESC = n：选择外围设备
    {ESCPOS_ESC, 0x63U, 2U}, // ESC c x n：选择纸张传感器等设置，x为子命令
    {ESCPOS_ESC, 0x32U, 0U}, // ESC 2：选择默认行间距
    {ESCPOS_ESC, 0x52U, 1U}, // ESC R n：选择国际字符集
    {ESCPOS_ESC, 0x74U, 1U}, // ESC t n：选择字符代码表
    {ESCPOS_ESC, 0x4AU, 1U}, // ESC J n：打印并进纸
    {ESCPOS_ESC, 0x4DU, 1U}, // ESC M n：选择字符字体
    {ESCPOS_ESC, 0x45U, 1U}, // ESC E n：打开或关闭加粗
    {ESCPOS_ESC, 0x24U, 2U}, // ESC $ nL nH：设置绝对横向位置
    {ESCPOS_FS,  0x26U, 0U}, // FS &：进入汉字模式
    {ESCPOS_GS,  0x62U, 1U}, // GS b n：打开或关闭平滑模式
    {ESCPOS_GS,  0x21U, 1U}, // GS ! n：选择字符尺寸
    {ESCPOS_GS,  0x56U, 2U}  // GS V A n：切纸
};

/*
- EscPosCharFilter_IsCommandPrefix：判断当前字节是否为ESC/POS命令前缀
- 1. 比较DLE、ESC、FS和GS四种前缀
- 2. 返回是否命中
- 入参：
- byte：待判断的输入字节
- 返回值：
- 1：当前字节是命令前缀
- 0：当前字节不是命令前缀
*/
static uint8_t EscPosCharFilter_IsCommandPrefix(uint8_t byte)
{
    if ((byte == ESCPOS_DLE) || (byte == ESCPOS_ESC) || (byte == ESCPOS_FS) || (byte == ESCPOS_GS))
    {
        return 1U;
    }

    return 0U;
}

/*
- EscPosCharFilter_FindFixedCommand：在固定长度命令表中查找命令
- 1. 按顺序比较命令前缀
- 2. 比较命令码
- 3. 命中后返回参数字节数
- 入参：
- prefix：命令前缀
- opcode：命令码
- parameter_count：用于返回命令码之后的参数字节数
- 返回值：
- 1：命令表中存在该命令
- 0：命令表中不存在该命令，或parameter_count为空
*/
static uint8_t EscPosCharFilter_FindFixedCommand(uint8_t prefix, uint8_t opcode, uint16_t *parameter_count)
{
    uint16_t index; // 固定命令表遍历下标

    if (parameter_count == NULL)
    {
        return 0U;
    }

    for (index = 0U; index < (uint16_t)(sizeof(EscPosFixedCommandTable) / sizeof(EscPosFixedCommandTable[0])); index++)
    {
        if ((EscPosFixedCommandTable[index].prefix == prefix) && (EscPosFixedCommandTable[index].opcode == opcode))
        {
            *parameter_count = EscPosFixedCommandTable[index].parameter_count;
            return 1U;
        }
    }

    return 0U;
}

/*
- EscPosCharFilter_ResetLayout：清除一个打印任务留下的坐标、编码和待输出格式
- 1. 清除横坐标和行起点
- 2. 清除上一字符宽度及GB18030多字节状态
- 3. 丢弃任务末尾尚未遇到下一字符的待换行和待空格
- 入参：
- filter：保存跨包排版状态的过滤器对象
- 返回值：
- 无
*/
static void EscPosCharFilter_ResetLayout(EscPosCharFilterTypeDef *filter)
{
    filter->last_horizontal_position = 0U;
    filter->line_origin_position = 0U;
    filter->horizontal_position_valid = 0U;
    filter->line_origin_valid = 0U;
    filter->text_started = 0U;
    filter->previous_character_width = 0U;
    filter->multibyte_remaining = 0U;
    filter->pending_line_break = 0U;
    filter->pending_space_count = 0U;
}

/*
- EscPosCharFilter_ApplyFixedCommand：解释会影响纯文本格式的固定长度命令
- 1. 对APD任务开头的ESC =和结尾的GS V生成任务边界事件并清除排版状态
- 2. 对ESC J非零走纸在已有文本后记录待输出换行
- 3. 对ESC $绝对横坐标判断换行、普通字距或缩进间隙
- 4. 将坐标间隙按当前Device Font的17 dot基本列宽换算为空格
- 入参：
- filter：保存格式和跨包状态的过滤器对象
- 返回值：
- ESCPOS_CHAR_FILTER_EVENT_JOB_START：识别到APD任务开始
- ESCPOS_CHAR_FILTER_EVENT_JOB_END：识别到APD任务结束
- ESCPOS_CHAR_FILTER_EVENT_NONE：当前命令没有任务边界含义
*/
static EscPosCharFilterEventTypeDef EscPosCharFilter_ApplyFixedCommand(EscPosCharFilterTypeDef *filter)
{
    uint16_t horizontal_position; // ESC $给出的目标横坐标
    uint16_t expected_position;   // 根据上一个字符宽度计算的连续排版坐标
    uint16_t gap_dots;            // 目标坐标相对连续排版坐标多出的点数
    uint16_t space_count;         // 点数间隙换算后的空格数量

    if ((filter->command_prefix == ESCPOS_ESC) && (filter->command_opcode == 0x3DU))
    {
        EscPosCharFilter_ResetLayout(filter);
        return ESCPOS_CHAR_FILTER_EVENT_JOB_START;
    }

    if ((filter->command_prefix == ESCPOS_GS) && (filter->command_opcode == 0x56U))
    {
        EscPosCharFilter_ResetLayout(filter);
        return ESCPOS_CHAR_FILTER_EVENT_JOB_END;
    }

    if ((filter->command_prefix == ESCPOS_ESC) && (filter->command_opcode == 0x4AU))
    {
        if ((filter->command_parameters[0] != 0U) && (filter->text_started != 0U))
        {
            filter->pending_line_break = 1U;
            filter->horizontal_position_valid = 0U;
        }
        return ESCPOS_CHAR_FILTER_EVENT_NONE;
    }

    if ((filter->command_prefix != ESCPOS_ESC) || (filter->command_opcode != 0x24U))
    {
        return ESCPOS_CHAR_FILTER_EVENT_NONE;
    }

    horizontal_position = (uint16_t)filter->command_parameters[0]
                        | ((uint16_t)filter->command_parameters[1] << 8U);

    if (filter->line_origin_valid == 0U)
    {
        filter->line_origin_position = horizontal_position;
        filter->line_origin_valid = 1U;
    }
    else if (horizontal_position < filter->line_origin_position)
    {
        filter->line_origin_position = horizontal_position;
    }

    if (filter->horizontal_position_valid == 0U)
    {
        if ((filter->pending_line_break != 0U) && (horizontal_position > filter->line_origin_position))
        {
            gap_dots = horizontal_position - filter->line_origin_position;
            space_count = (gap_dots + (ESCPOS_ASCII_CHARACTER_DOTS / 2U)) / ESCPOS_ASCII_CHARACTER_DOTS;
            filter->pending_space_count = (space_count > ESCPOS_MAX_NORMALIZED_SPACES)
                                        ? ESCPOS_MAX_NORMALIZED_SPACES
                                        : (uint8_t)space_count;
        }

        filter->last_horizontal_position = horizontal_position;
        filter->horizontal_position_valid = 1U;
        return ESCPOS_CHAR_FILTER_EVENT_NONE;
    }

    if (horizontal_position <= filter->last_horizontal_position)
    {
        if (filter->text_started != 0U)
        {
            filter->pending_line_break = 1U;
        }

        gap_dots = (horizontal_position > filter->line_origin_position)
                 ? (uint16_t)(horizontal_position - filter->line_origin_position)
                 : 0U;
        space_count = (gap_dots + (ESCPOS_ASCII_CHARACTER_DOTS / 2U)) / ESCPOS_ASCII_CHARACTER_DOTS;
        filter->pending_space_count = (space_count > ESCPOS_MAX_NORMALIZED_SPACES)
                                    ? ESCPOS_MAX_NORMALIZED_SPACES
                                    : (uint8_t)space_count;
    }
    else
    {
        expected_position = filter->last_horizontal_position + filter->previous_character_width;
        if (horizontal_position > expected_position)
        {
            gap_dots = horizontal_position - expected_position;
            space_count = (gap_dots + (ESCPOS_ASCII_CHARACTER_DOTS / 2U)) / ESCPOS_ASCII_CHARACTER_DOTS;
            filter->pending_space_count = (space_count > ESCPOS_MAX_NORMALIZED_SPACES)
                                        ? ESCPOS_MAX_NORMALIZED_SPACES
                                        : (uint8_t)space_count;
        }
    }

    filter->last_horizontal_position = horizontal_position;
    return ESCPOS_CHAR_FILTER_EVENT_NONE;
}

/*
- EscPosCharFilter_RecordEvent：记录一个与过滤输出位置关联的任务边界事件
- 1. 忽略NONE事件
- 2. 检查事件数组剩余容量
- 3. 保存事件类型及其发生时的输出偏移
- 入参：
- event_type：需要记录的任务边界类型
- output_offset：事件发生前已经生成的过滤字符字节数
- events：事件输出数组
- event_capacity：事件数组可容纳的元素个数
- event_count：当前已经记录的事件数量
- 返回值：
- 1：事件无需记录或已经成功写入
- 0：事件数组空间不足
*/
static uint8_t EscPosCharFilter_RecordEvent(EscPosCharFilterEventTypeDef event_type, uint16_t output_offset, EscPosCharFilterEventType *events, uint16_t event_capacity, uint16_t *event_count)
{
    if (event_type == ESCPOS_CHAR_FILTER_EVENT_NONE)
    {
        return 1U;
    }
    if (*event_count >= event_capacity)
    {
        return 0U;
    }

    events[*event_count].output_offset = output_offset;
    events[*event_count].type = event_type;
    (*event_count)++;
    return 1U;
}

/*
- EscPosCharFilter_AppendPendingFormat：在下一个文本字符前输出待处理的换行和缩进
- 1. 计算CRLF、空格及当前字符所需总容量
- 2. 容量足够时依次输出CRLF和空格
- 3. 清除已经输出的待处理格式状态
- 入参：
- filter：保存待输出格式的过滤器对象
- output：过滤结果缓冲区
- output_capacity：结果缓冲区容量
- output_index：当前结果写入下标
- 返回值：
- 1：格式输出完成
- 0：输出缓冲区容量不足，未修改待处理格式
*/
static uint8_t EscPosCharFilter_AppendPendingFormat(EscPosCharFilterTypeDef *filter, uint8_t *output, uint16_t output_capacity, uint16_t *output_index)
{
    uint16_t required_length; // 待处理格式占用的输出字节数
    uint8_t index;            // 空格输出循环下标

    required_length = filter->pending_space_count;
    if (filter->pending_line_break != 0U)
    {
        required_length += 2U;
    }

    if (((uint32_t)(*output_index) + required_length + 1U) > output_capacity)
    {
        return 0U;
    }

    if (filter->pending_line_break != 0U)
    {
        output[*output_index] = (uint8_t)'\r';
        (*output_index)++;
        output[*output_index] = (uint8_t)'\n';
        (*output_index)++;
    }

    for (index = 0U; index < filter->pending_space_count; index++)
    {
        output[*output_index] = (uint8_t)' ';
        (*output_index)++;
    }

    filter->pending_line_break = 0U;
    filter->pending_space_count = 0U;
    return 1U;
}

/*
- EscPosCharFilter_Init：初始化ESC/POS字符过滤器对象
- 1. 检查过滤器对象是否有效
- 2. 将状态设置为普通字符流
- 3. 清空命令参数计数和错误记录
- 入参：
- filter：待初始化的过滤器对象
- 返回值：
- 无
*/
void EscPosCharFilter_Init(EscPosCharFilterTypeDef *filter)
{
    if (filter == NULL)
    {
        return;
    }

    filter->state = ESCPOS_CHAR_FILTER_TEXT;
    filter->remaining_parameter_count = 0U;
    filter->command_prefix = 0U;
    filter->command_opcode = 0U;
    filter->command_parameters[0] = 0U;
    filter->command_parameters[1] = 0U;
    filter->command_parameter_index = 0U;
    filter->unsupported_prefix = 0U;
    filter->unsupported_opcode = 0U;
    EscPosCharFilter_ResetLayout(filter);
}

/*
- EscPosCharFilter_Reset：清除跨包解析状态并恢复到文本状态
- 1. 调用初始化逻辑
- 2. 丢弃尚未完成的命令头或命令参数
- 入参：
- filter：待复位的过滤器对象
- 返回值：
- 无
*/
void EscPosCharFilter_Reset(EscPosCharFilterTypeDef *filter)
{
    EscPosCharFilter_Init(filter);
}

/*
- EscPosCharFilter_Process：流式过滤一段ESC/POS输入并输出字符字节
- 1. 检查输入、输出和状态机参数
- 2. 在TEXT状态输出ASCII、GBK/GB18030字符以及直接出现的TAB、CR、LF
- 3. 识别命令前缀并等待命令码
- 4. 根据命令表跳过固定数量的命令参数
- 5. 识别GS ( J的pL、pH变长结构并跨输入段跳过数据
- 6. 将ESC $坐标变化和ESC J走纸规范化为空格及CRLF
- 7. 按字符输出偏移记录ESC =和GS V对应的任务开始、结束事件
- 8. 保存未完成状态供下一段输入继续处理
- 入参：
- filter：保存跨包解析状态的过滤器对象
- input：本轮输入字节流
- input_length：本轮输入字节数
- output：用于保存过滤后字符字节的缓冲区
- output_capacity：输出缓冲区总容量
- output_length：用于返回本轮实际输出字节数
- events：用于保存任务开始和结束事件的数组
- event_capacity：事件数组可容纳的元素个数
- event_count：用于返回本轮实际事件数量
- 返回值：
- ESCPOS_CHAR_FILTER_STATUS_OK：本轮处理成功
- ESCPOS_CHAR_FILTER_STATUS_INVALID_ARGUMENT：输入参数无效
- ESCPOS_CHAR_FILTER_STATUS_OUTPUT_FULL：输出缓冲区容量不足
- ESCPOS_CHAR_FILTER_STATUS_EVENT_FULL：事件缓冲区容量不足
- ESCPOS_CHAR_FILTER_STATUS_UNSUPPORTED_COMMAND：遇到未知命令
- ESCPOS_CHAR_FILTER_STATUS_STATE_ERROR：过滤器已经处于错误状态
*/
EscPosCharFilterStatusTypeDef EscPosCharFilter_Process(EscPosCharFilterTypeDef *filter, const uint8_t *input, uint16_t input_length, uint8_t *output, uint16_t output_capacity, uint16_t *output_length, EscPosCharFilterEventType *events, uint16_t event_capacity, uint16_t *event_count)
{
    uint16_t input_index;  // 当前读取的输入字节下标
    uint16_t output_index; // 当前写入的输出字节下标
    uint16_t parameter_count; // 查询到的固定参数字节数
    uint8_t byte;          // 当前处理的输入字节
    EscPosCharFilterEventTypeDef event_type; // 当前完成命令产生的任务边界事件

    if ((output_length == NULL) || (event_count == NULL))
    {
        return ESCPOS_CHAR_FILTER_STATUS_INVALID_ARGUMENT;
    }

    *output_length = 0U;
    *event_count = 0U;

    if ((filter == NULL) || ((input_length > 0U) && (input == NULL)) || ((output_capacity > 0U) && (output == NULL)) || ((event_capacity > 0U) && (events == NULL)))
    {
        return ESCPOS_CHAR_FILTER_STATUS_INVALID_ARGUMENT;
    }

    if (filter->state == ESCPOS_CHAR_FILTER_ERROR)
    {
        return ESCPOS_CHAR_FILTER_STATUS_STATE_ERROR;
    }

    output_index = 0U;

    for (input_index = 0U; input_index < input_length; input_index++)
    {
        byte = input[input_index];

        switch (filter->state)
        {
            case ESCPOS_CHAR_FILTER_TEXT:
                if (EscPosCharFilter_IsCommandPrefix(byte) != 0U)
                {
                    filter->command_prefix = byte;
                    filter->state = ESCPOS_CHAR_FILTER_WAIT_OPCODE;
                }
                else if (((byte >= 0x20U) && (byte != 0x7FU)) || (byte == 0x09U) || (byte == 0x0AU) || (byte == 0x0DU))
                {
                    if (EscPosCharFilter_AppendPendingFormat(filter, output, output_capacity, &output_index) == 0U)
                    {
                        *output_length = output_index;
                        return ESCPOS_CHAR_FILTER_STATUS_OUTPUT_FULL;
                    }

                    output[output_index] = byte;
                    output_index++;

                    if (filter->multibyte_remaining == 0U)
                    {
                        if ((byte >= 0x81U) && (byte <= 0xFEU))
                        {
                            filter->multibyte_remaining = 1U;
                            filter->previous_character_width = ESCPOS_CHINESE_CHARACTER_DOTS;
                        }
                        else
                        {
                            filter->previous_character_width = ESCPOS_ASCII_CHARACTER_DOTS;
                        }
                    }
                    else if (filter->multibyte_remaining == 1U)
                    {
                        // GB18030第二字节为0x30～0x39时，转入四字节字符的第三字节。
                        filter->multibyte_remaining = ((byte >= 0x30U) && (byte <= 0x39U)) ? 2U : 0U;
                    }
                    else if (filter->multibyte_remaining == 2U)
                    {
                        filter->multibyte_remaining = 3U;
                    }
                    else
                    {
                        filter->multibyte_remaining = 0U;
                    }

                    filter->text_started = 1U;
                }
                else
                {
                    // 忽略NUL、FF等不承载普通文本格式的单字节控制字符。
                }
                break;

            case ESCPOS_CHAR_FILTER_WAIT_OPCODE:
                parameter_count = 0U;
                filter->command_opcode = byte;
                filter->command_parameter_index = 0U;
                filter->command_parameters[0] = 0U;
                filter->command_parameters[1] = 0U;

                if ((filter->command_prefix == ESCPOS_GS) && (byte == ESCPOS_GS_PAREN_OPCODE))
                {
                    filter->state = ESCPOS_CHAR_FILTER_WAIT_GS_PAREN_FUNCTION;
                    break;
                }

                if (EscPosCharFilter_FindFixedCommand(filter->command_prefix, byte, &parameter_count) == 0U)
                {
                    filter->unsupported_prefix = filter->command_prefix;
                    filter->unsupported_opcode = byte;
                    filter->state = ESCPOS_CHAR_FILTER_ERROR;
                    *output_length = output_index;
                    return ESCPOS_CHAR_FILTER_STATUS_UNSUPPORTED_COMMAND;
                }

                filter->remaining_parameter_count = parameter_count;

                if (filter->remaining_parameter_count == 0U)
                {
                    event_type = EscPosCharFilter_ApplyFixedCommand(filter);
                    if (EscPosCharFilter_RecordEvent(event_type, output_index, events, event_capacity, event_count) == 0U)
                    {
                        *output_length = output_index;
                        return ESCPOS_CHAR_FILTER_STATUS_EVENT_FULL;
                    }
                    filter->command_prefix = 0U;
                    filter->command_opcode = 0U;
                    filter->state = ESCPOS_CHAR_FILTER_TEXT;
                }
                else
                {
                    filter->state = ESCPOS_CHAR_FILTER_SKIP_PARAMETERS;
                }
                break;

            case ESCPOS_CHAR_FILTER_WAIT_GS_PAREN_FUNCTION:
                if (byte != ESCPOS_GS_PAREN_FUNCTION_J)
                {
                    filter->unsupported_prefix = filter->command_prefix;
                    filter->unsupported_opcode = byte;
                    filter->state = ESCPOS_CHAR_FILTER_ERROR;
                    *output_length = output_index;
                    return ESCPOS_CHAR_FILTER_STATUS_UNSUPPORTED_COMMAND;
                }

                filter->state = ESCPOS_CHAR_FILTER_WAIT_VARIABLE_LENGTH_LOW;
                break;

            case ESCPOS_CHAR_FILTER_WAIT_VARIABLE_LENGTH_LOW:
                filter->remaining_parameter_count = (uint16_t)byte;
                filter->state = ESCPOS_CHAR_FILTER_WAIT_VARIABLE_LENGTH_HIGH;
                break;

            case ESCPOS_CHAR_FILTER_WAIT_VARIABLE_LENGTH_HIGH:
                filter->remaining_parameter_count |= ((uint16_t)byte << 8U);

                if (filter->remaining_parameter_count == 0U)
                {
                    event_type = EscPosCharFilter_ApplyFixedCommand(filter);
                    if (EscPosCharFilter_RecordEvent(event_type, output_index, events, event_capacity, event_count) == 0U)
                    {
                        *output_length = output_index;
                        return ESCPOS_CHAR_FILTER_STATUS_EVENT_FULL;
                    }
                    filter->command_prefix = 0U;
                    filter->command_opcode = 0U;
                    filter->state = ESCPOS_CHAR_FILTER_TEXT;
                }
                else
                {
                    filter->state = ESCPOS_CHAR_FILTER_SKIP_PARAMETERS;
                }
                break;

            case ESCPOS_CHAR_FILTER_SKIP_PARAMETERS:
                if (filter->command_parameter_index < (uint8_t)sizeof(filter->command_parameters))
                {
                    filter->command_parameters[filter->command_parameter_index] = byte;
                }
                filter->command_parameter_index++;
                filter->remaining_parameter_count--;

                if (filter->remaining_parameter_count == 0U)
                {
                    event_type = EscPosCharFilter_ApplyFixedCommand(filter);
                    if (EscPosCharFilter_RecordEvent(event_type, output_index, events, event_capacity, event_count) == 0U)
                    {
                        *output_length = output_index;
                        return ESCPOS_CHAR_FILTER_STATUS_EVENT_FULL;
                    }
                    filter->command_prefix = 0U;
                    filter->command_opcode = 0U;
                    filter->state = ESCPOS_CHAR_FILTER_TEXT;
                }
                break;

            case ESCPOS_CHAR_FILTER_ERROR:
            default:
                filter->state = ESCPOS_CHAR_FILTER_ERROR;
                *output_length = output_index;
                return ESCPOS_CHAR_FILTER_STATUS_STATE_ERROR;
        }
    }

    *output_length = output_index;
    return ESCPOS_CHAR_FILTER_STATUS_OK;
}
