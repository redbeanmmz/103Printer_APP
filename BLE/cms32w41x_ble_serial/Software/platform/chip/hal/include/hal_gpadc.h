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
 * @file    hal_gp_adc.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_GPADC_H__
#define __HAL_GPADC_H__

/** Enum Constant */
enum HAL_GPADC_CH
{
	HAL_GPADC_CH0 = 0, /** source from GPIO_10 */
	HAL_GPADC_CH1 = 1, /** source from GPIO_12 */
	HAL_GPADC_CH2 = 2, /** source from GPIO_13 */
	HAL_GPADC_CH3 = 3, /** source from GPIO_14 */
	HAL_GPADC_CH4 = 4, /** detect die temperature */
	HAL_GPADC_CH5 = 5, /** for vcore calibration */
	HAL_GPADC_CH6 = 6, /** for charger*/
	HAL_GPADC_CH7 = 7, /** vbatt monitor */

};
    /** defining types:ADC_CH */

/** Enum Constant */
enum HAL_GPADC_CLK
{
    ADC_CLK_16M     = 0,
    ADC_CLK_8M      = 1,
    ADC_CLK_4M      = 2,
    ADC_CLK_2M      = 3,
    ADC_CLK_1M      = 4,
    ADC_CLK_500K    = 5,
    ADC_CLK_250K    = 6,
};

enum HAL_GPADC_SAMPLE_TYPE
{
    // read Vbat value, (unit: mV)
    GPADC_READ_VBATT                = 0,
    GPADC_READ_TEMPERATURE          = 1,

    // read out IO milli-voltage, caller should multiple
    GPADC_READ_EXTERNAL_VBATT       = 2,
    GPADC_READ_EXTERNAL_GPIO10_VOLT = 3,
    GPADC_READ_EXTERNAL_GPIO12_VOLT = 4,
    GPADC_READ_EXTERNAL_GPIO13_VOLT = 5,
    GPADC_READ_EXTERNAL_GPIO14_VOLT = 6,

    GPADC_READ_VCORE                = 7,

    GPADC_READ_EXT_VBATT_WITH_TS    = 8,
};


/// ADC configuration
typedef struct
{
	//channel
	enum HAL_GPADC_CH ch;
	enum HAL_GPADC_CLK clk;
	unsigned char start_dly;
    unsigned char clk_num;
} adc_config_t;


/**
**************************************************************************************
* @brief  init adc,default work in 8MHz CLK
* @param  channel
		  clk	
* @return none
**************************************************************************************
*/
void hal_gpadc_init( adc_config_t *cfg);

/**
**************************************************************************************
* @brief  enable and disable ADC module
* @param  en 1-enable; 0-disable
* @return none
**************************************************************************************
*/
void hal_gpadc_enable( bool en );

/**
**************************************************************************************
* @brief  trigger ADC sampled data 
* @param  0-1 transition
* @return none
**************************************************************************************
*/
void hal_gpadc_trigger(void);

/**
**************************************************************************************
* @brief  read adc voltage
* @param  ch channel sel,please use ch enum definition
* @return:adc value
**************************************************************************************
*/
uint16_t hal_gpadc_get_sample( uint8_t ch /**/ );

/**
**************************************************************************************
* @brief  get adc status
* @param  ch channel sel,please use ch enum definition
* @return:status
**************************************************************************************
*/
uint16_t hal_gpadc_get_status(uint8_t ch);

/**
**************************************************************************************
* @brief  reset adc status
* @param  ch channel sel,please use ch enum definition
* @return:no
**************************************************************************************
*/
void hal_gpadc_reset(void);

/**
 **************************************************************************************
 * @brief  	hal_gpadc_read_parameter is simple API to read out values through GPADC.
 *
 * @param  	type, see @enum GPADC_SAMPLE_TYPE
 *
 * @return 	GPADC sample value
 **************************************************************************************
 */
double hal_gpadc_read_parameter(uint8_t type);


/**
 **************************************************************************************
 * @brief  	hal_gpadc_temp_sensor_init is simple API to configure temperature sensor through GPADC.
 *
 * @param  	void
 *
 * @return 	void
 **************************************************************************************
 */
void hal_gpadc_temp_sensor_init(void);


#endif

