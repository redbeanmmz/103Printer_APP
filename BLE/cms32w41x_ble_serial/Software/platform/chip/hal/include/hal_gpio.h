/**
 * Copyright (c) 2019 - 2023, Cmsemicon
 *
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this
 *    list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form, except as embedded into a Cmsemicon
 *    integrated circuit in a product or a software update for such product,
 *    must reproduce the above copyright notice, this list of conditions and the
 *    following disclaimer in the documentation and/or other materials provided
 *    with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived from this
 *    software without specific prior written permission.
 *
 * 4. Any software provided in binary form under this license must not be reverse
 *    engineered, decompiled, modified and/or disassembled.
 *
 * Third party software included in this distribution is subject to the
 * additional license terms as defined in the /docs/licenses directory.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY, NONINFRINGEMENT, AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE
 * GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT
 * OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/**
 *****************************************************************************
 * @file    hal_gpio.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_GPIO_H__
#define __HAL_GPIO_H__


#define HAL_GPIO_MAX_DRV_STRENGTH       3


/** This type is used to name all the GPIO.  */ 
enum HAL_GPIO_PIN_NUMBER
{
    GPIO_0 = 0,
    GPIO_1,
    GPIO_2,
    GPIO_3,
    GPIO_4,
    GPIO_5,
    GPIO_6,
    GPIO_7,
    GPIO_8,
    GPIO_9,
    GPIO_10,
    GPIO_11,
    GPIO_12,
    GPIO_13,
    GPIO_14,
    GPIO_15,
    GPIO_16,
    GPIO_17,
    GPIO_18,
    GPIO_19,
    GPIO_20,
    GPIO_21,
    GPIO_NUM_RESERVED = 22
};


enum HAL_GPIO_PULL_TYPE
{
    HAL_GPIO_PULL_NONE          = 0,
    HAL_GPIO_PULL_UP            = 1,
    HAL_GPIO_PULL_DOWN          = 2,
};

enum HAL_GPIO_INT_CFG_TYPE
{
    HAL_GPIO_INT_DFT_EN         = 0x0001,

    /** true: gpio in high or rising active;   false:in low or falling active*/ 
    HAL_GPIO_INT_RISING         = 0x0002,

    /**level detect mode flag, edge detect mode */
    HAL_GPIO_INT_LEVEL          = 0x0004,

    HAL_GPIO_INT_DEBOUNCE       = 0x0008,
};

/** This structure is used to define on which occasion an interrupt  */ 
typedef struct
{
    bool int_en;
    bool rising;    /**< true: gpio in high or rising active;   false:in low or falling active*/  
    bool debounce;  
    bool level;     /**< true: level detect mode ; false:edge detect mode */    
}hal_gpio_irq_cfg_t;


/** This structure is used to define the initial state of a GPIO when it is opened by a call to #hal_gpio_open */ 
typedef struct
{
    uint8_t     gpio_num;
    
    /**< Direction of the GPIO; ture: input   false: output */
    bool        input;

    /*default output value, only for output GPIO, 0: low level, 1: high level.*/
    uint8_t     out_value;

    /*user callback function called in Irq routine*/
    void        (*callback)(uint8_t gpio_num);

    /*interrupt configuration, see @enum HAL_GPIO_INT_CFG_TYPE*/
    uint16_t    int_cfg;
}hal_gpio_cfg_t;


void hal_gpio_module_init(void);

/**
 **************************************************************************************
 * @brief  gpio configuration
 *
 * @param  cfg, see structure hal_gpio_cfg_t.
 *
 * @return none
 **************************************************************************************
 */
void hal_gpio_open(const hal_gpio_cfg_t* cfg);

void hal_gpio_open_v2(const hal_gpio_cfg_t* cfg, bool wakeup);


/**
 **************************************************************************************
 * @brief  close gpio module
 *
 * @param  gpio_num, see @enum HAL_GPIO_PIN_NUMBER
 *
 * @return none
 **************************************************************************************
 */ 
void hal_gpio_close(uint8_t gpio_num);

/**
 **************************************************************************************
 * @brief  enable gpio output
 * @param  gpio_num gpio Identifier 
 * @return none
 **************************************************************************************
 */ 
void hal_gpio_output_en(uint8_t gpio_num);

/**
 **************************************************************************************
 * @brief  gpio configuration; enable gpio input.
 * @param  gpio_num gpio Identifier. 
 * @return none
 **************************************************************************************
 */ 
void hal_gpio_input_en(uint8_t gpio_num);

/**
 **************************************************************************************
 * @brief  gpio configuration; set '1' to the given gpio
 * @param  gpio_num gpio Identifier. 
 * @return none
 **************************************************************************************
 */ 
void hal_gpio_set_bit(uint8_t gpio_num);

/**
 **************************************************************************************
 * @brief   gpio configuration; clear the given GPIO
 * @param   gpio_num gpio Identifier 
 * @return  none
 **************************************************************************************
 */ 
void hal_gpio_clr_bit(uint8_t gpio_num);

/**
 **************************************************************************************
 * @brief  gpio configuration; read value of GPIO.
 *
 * @param  gpio_num, see @enum HAL_GPIO_PIN_NUMBER
 *
 * @return 0 or 1.
 **************************************************************************************
 */ 
uint8_t hal_gpio_read(uint8_t gpio_num);

/**
 **************************************************************************************
 * @brief  gpio int configuration; initialize interrupt
 *
 * @param  gpio_num, see @enum HAL_GPIO_PIN_NUMBER
 *
 * @param  cfg, see @enum HAL_GPIO_INT_CFG_TYPE.
 *
 * @param  callback, user callback function called in Irq routine
 *
 * @return none
 **************************************************************************************
 */ 
void hal_gpio_interrupt_init(uint8_t gpio_num, hal_gpio_irq_cfg_t* gpio_cfg);
 
/**
 **************************************************************************************
 * @brief  hal_gpio_set_pull_type is used to set gpio mode, pull none/up/down.
 *
 * @param  gpio_num, see @enum HAL_GPIO_PIN_NUMBER
 *
 * @param  pull_type, see @enum enum HAL_GPIO_PULL_TYPE
 *
 * @return none
 **************************************************************************************
 */ 
void hal_gpio_set_pull_type(uint8_t gpio_num, uint8_t pull_type);

/**
 **************************************************************************************
 * @brief  hal_gpio_set_drv_strength is used to set driver strength for specified gpio.
 *
 * @param  gpio_num, see @enum HAL_GPIO_PIN_NUMBER
 *
 * @param  drv_strength, value range 0~3.
 *
 * @return none
 **************************************************************************************
 */ 
void hal_gpio_set_drv_strength(uint8_t gpio_num, uint8_t drv_strength);

/**
 **************************************************************************************
 * @brief  hal_gpio_enable_irq is used to enable/disable interrupt for specified gpio,
 *                  especially for those gpios that interrupt were set to level trigger.
 *
 * @param  gpio_num, see @enum HAL_GPIO_PIN_NUMBER
 *
 * @param  drv_strength, value range 0~3.
 *
 * @return none
 **************************************************************************************
 */ 
void hal_gpio_enable_irq(uint8_t gpio_num, uint8_t enable);

    
/**
 **************************************************************************************
 * @brief  gpio function configuration
 * @param  gpio_num theselected gpio will be set as a GPIO function
 * @return none
 **************************************************************************************
 */ 
void hal_gpio_function_select(uint8_t gpio_num);

void hal_gpio_set_pull_resistance_value(uint8_t gpio_num, uint8_t value);

#endif



