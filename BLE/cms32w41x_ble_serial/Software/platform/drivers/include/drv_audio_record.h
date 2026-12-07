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
 * @file    drv_audio_record.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __DRV_AUDIO_RECORD_H__
#define __DRV_AUDIO_RECORD_H__

/*valid range: 0x01~0x0F, 0x01=-12DB, 0x0F=16DB, 2 dbs per step.*/
#define AUDIO_RECORD_VOLUME             0x0A

#define AUDIO_RECORD_GAIN               0x05


enum AUDIO_RECORD_SAMPLE_RATE
{
    /*8K sample rate, 16-bits per sample*/
    AUDIO_RECORD_SR_8000            = 0,

    /*16K sample rate, 16-bits per sample.*/
    AUDIO_RECORD_SR_16000           = 1,
    
    /*32K sample rate, 16-bits per sample.*/
    AUDIO_RECORD_SR_32000           = 2,

    AUDIO_RECORD_SR_RESERVED
};

enum AUDIO_ENCODE_TYPE
{
    /*16-bits PCM raw data*/
    AUDIO_ENCODE_RAW_PCM            = 0,

    /*ouput data would be encoded by ADPCM encoder, compression ratio 1/4.*/
    AUDIO_ENCODE_ADPCM              = 1,

    AUDIO_ENCODE_RESERVED
};

enum AUDIO_RECORD_SOURCE_TYPE
{
    /*analog microphone used.*/
    AUDIO_RECORD_SOURCE_ANALOG      = 0x00,

    /*digital microphone used.*/
    AUDIO_RECORD_SOURCE_DIGITAL     = 0x01,

    AUDIO_RECORD_SOURCE_RESERVED
};


/**
 **************************************************************************************
 * @brief  This function is used to allocate resources for recording, and configure recording 
 *           hardware.
 *
 * @param  encode_type, see @enum AUDIO_RECORD_ENCODE_TYPE.
 * 
 * @param  source, see @enum AUDIO_RECORD_SOURCE_TYPE.
 *
 * @param  sr_type, sample rate type, see @enum AUDIO_RECORD_SAMPLE_RATE.
 *
 * @param  mem_size, specify how many memories to store raw PCM data, maximum is 32K bytes.
 *
 * @return see @enum COMMON_ERR_CODES.
 *************************************************************************************
 */
uint8_t audio_record_open(uint8_t encode_type, uint8_t source, uint8_t sr_type, uint32_t mem_size);

/**
 **************************************************************************************
 * @brief  This function is used to start recording. 
 *
 * @param  frame_buf, uesd to receive encoded data or raw PCM data, and it could be 
 *           set to NULL when encode_tye was set to AUDIO_ENCODE_RAW_PCM.
 *
 * @return see @enum COMMON_ERR_CODES.
 *************************************************************************************
 */
uint8_t audio_record_start(uint8_t * frame_buf);

/**
 **************************************************************************************
 * @brief  This function is uesd to receive encoded data or raw PCM data, and if frame_buf
 *              was set to NULL when audio_record_start called, this function SHOULD NOT be used.
 * 
 * @param  frame_buf, uesd to receive encoded data or raw PCM data
 *
 * @return see @enum COMMON_ERR_CODES.
 *************************************************************************************
 */
uint8_t audio_record_receive_next_frame(uint8_t * frame_buf);

/**
 **************************************************************************************
 * @brief  This function is used to retrieve the begining address of the current raw PCM frame.
 *
 * @param  none.
 *
 * @return the begining address of the current frame recorded.
 *************************************************************************************
 */
void * audio_record_get_frame(void);

/**
 **************************************************************************************
 * @brief  This function is used to stop/pause the recording process.
 *
 * @param  none.
 *
 * @return none.
 *************************************************************************************
 */
void audio_record_stop(void);

/**
 **************************************************************************************
 * @brief  This function is used to free recources and close recording hardware.
 *
 * @param  none.
 *
 * @return none.
 *************************************************************************************
 */
void audio_record_close(void);

/**
 **************************************************************************************
 * @brief  This function is used to free recources and close recording hardware.
 *
 * @param  none.
 *
 * @return none.
 *************************************************************************************
 */
void audio_record_calib(void);
#endif

