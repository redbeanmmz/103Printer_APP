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
 * @file     _reg_i2c.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_I2C_H__
#define __REG_I2C_H__



//MACROS of register CTRL
#define I2C_CTRL_TX_EMPTY_CTRL                                                (1<<8)
#define I2C_CTRL_STOP_DET_IFADDRESSED                                         (1<<7)
#define I2C_CTRL_IC_SLAVE_DISABLE                                             (1<<6)
#define I2C_CTRL_IC_RESTART_EN                                                (1<<5)
#define I2C_CTRL_IC_10BITADDR_MASTER                                          (1<<4)
#define I2C_CTRL_IC_10BITADDR_SLAVE                                           (1<<3)
#define I2C_CTRL_SPEED_MASK                                                   (0x6UL)
#define I2C_CTRL_SPEED(N)                                                     (((N)<<1)&0x6UL)
#define I2C_CTRL_MASTER_MODE                                                  (1<<0)


//MACROS of register TGT_ADDR
#define I2C_TGT_ADDR_DEVICE_ID                                                (1<<13)
#define I2C_TGT_ADDR_SPECIAL                                                  (1<<11)
#define I2C_TGT_ADDR_GC_OR_START                                              (1<<10)
#define I2C_TGT_ADDR_IC_TAR_MASK                                              (0x3FFUL)
#define I2C_TGT_ADDR_IC_TAR(N)                                                (((N)<<0)&0x3FFUL)


//MACROS of register SLAVE_ADDR
#define I2C_SLAVE_ADDR_IC_SAR_MASK                                            (0x3FFUL)
#define I2C_SLAVE_ADDR_IC_SAR(N)                                              (((N)<<0)&0x3FFUL)


//MACROS of register DATA_CMD
#define I2C_DATA_CMD_FIRST_DATA_BYTE                                          (1<<11)
#define I2C_DATA_CMD_RESTART                                                  (1<<10)
#define I2C_DATA_CMD_STOP                                                     (1<<9)
#define I2C_DATA_CMD_CMD                                                      (1<<8)
#define I2C_DATA_CMD_DAT_MASK                                                 (0xFFUL)
#define I2C_DATA_CMD_DAT(N)                                                   (((N)<<0)&0xFFUL)


//MACROS of register SCL_CLK_HI
#define I2C_SCL_CLK_HI_IC_SS_SCL_HCNT_MASK                                    (0xFFFFUL)
#define I2C_SCL_CLK_HI_IC_SS_SCL_HCNT(N)                                      (((N)<<0)&0xFFFFUL)


//MACROS of register SCL_CLK_LOW
#define I2C_SCL_CLK_LOW_IC_SS_SCL_LCNT_MASK                                   (0xFFFFUL)
#define I2C_SCL_CLK_LOW_IC_SS_SCL_LCNT(N)                                     (((N)<<0)&0xFFFFUL)


//MACROS of register FAST_SCL_CLK_HI
#define I2C_FAST_SCL_CLK_HI_IC_FS_SCL_HCNT_MASK                               (0xFFFFUL)
#define I2C_FAST_SCL_CLK_HI_IC_FS_SCL_HCNT(N)                                 (((N)<<0)&0xFFFFUL)


//MACROS of register FAST_SCL_CLK_LOW
#define I2C_FAST_SCL_CLK_LOW_IC_FS_SCL_LCNT_MASK                              (0xFFFFUL)
#define I2C_FAST_SCL_CLK_LOW_IC_FS_SCL_LCNT(N)                                (((N)<<0)&0xFFFFUL)


//MACROS of register INT_STATUS
#define I2C_INT_STATUS_R_SCL_STUCK_AT_LOW                                     (1<<14)
#define I2C_INT_STATUS_R_MST_ON_HOLD                                          (1<<13)
#define I2C_INT_STATUS_R_RESTART_DET                                          (1<<12)
#define I2C_INT_STATUS_R_GEN_CALL                                             (1<<11)
#define I2C_INT_STATUS_R_START_DET                                            (1<<10)
#define I2C_INT_STATUS_R_STOP_DET                                             (1<<9)
#define I2C_INT_STATUS_R_ACTIVITY                                             (1<<8)
#define I2C_INT_STATUS_R_RX_DONE                                              (1<<7)
#define I2C_INT_STATUS_R_TX_ABRT                                              (1<<6)
#define I2C_INT_STATUS_R_RD_REQ                                               (1<<5)
#define I2C_INT_STATUS_R_TX_EMPTY                                             (1<<4)
#define I2C_INT_STATUS_R_TX_OVER                                              (1<<3)
#define I2C_INT_STATUS_R_RX_FULL                                              (1<<2)
#define I2C_INT_STATUS_R_RX_OVER                                              (1<<1)
#define I2C_INT_STATUS_R_RX_UNDER                                             (1<<0)


//MACROS of register INT_MSK
#define I2C_INT_MSK_M_GEN_CALL                                                (1<<11)
#define I2C_INT_MSK_M_START_DET                                               (1<<10)
#define I2C_INT_MSK_M_STOP_DET                                                (1<<9)
#define I2C_INT_MSK_M_ACTIVITY                                                (1<<8)
#define I2C_INT_MSK_M_RX_DONE                                                 (1<<7)
#define I2C_INT_MSK_M_TX_ABRT                                                 (1<<6)
#define I2C_INT_MSK_M_RD_REQ                                                  (1<<5)
#define I2C_INT_MSK_M_TX_EMPTY                                                (1<<4)
#define I2C_INT_MSK_M_TX_OVER                                                 (1<<3)
#define I2C_INT_MSK_M_RX_FULL                                                 (1<<2)
#define I2C_INT_MSK_M_RX_OVER                                                 (1<<1)
#define I2C_INT_MSK_M_RX_UNDER                                                (1<<0)


//MACROS of register RAW_INT_STATUS
#define I2C_RAW_INT_STATUS_SCL_STUCK_AT_LOW                                   (1<<14)
#define I2C_RAW_INT_STATUS_M_MST_ON_HOLD                                      (1<<13)
#define I2C_RAW_INT_STATUS_RESTART_DET                                        (1<<12)
#define I2C_RAW_INT_STATUS_GEN_CALL                                           (1<<11)
#define I2C_RAW_INT_STATUS_START_DET                                          (1<<10)
#define I2C_RAW_INT_STATUS_STOP_DET                                           (1<<9)
#define I2C_RAW_INT_STATUS_ACTIVITY                                           (1<<8)
#define I2C_RAW_INT_STATUS_RX_DONE                                            (1<<7)
#define I2C_RAW_INT_STATUS_TX_ABRT                                            (1<<6)
#define I2C_RAW_INT_STATUS_RD_REQ                                             (1<<5)
#define I2C_RAW_INT_STATUS_TX_EMPTY                                           (1<<4)
#define I2C_RAW_INT_STATUS_TX_OVER                                            (1<<3)
#define I2C_RAW_INT_STATUS_RX_FULL                                            (1<<2)
#define I2C_RAW_INT_STATUS_RX_OVER                                            (1<<1)
#define I2C_RAW_INT_STATUS_RX_UNDER                                           (1<<0)


//MACROS of register RX_FIFO_THRES
#define I2C_RX_FIFO_THRES_RX_TL_MASK                                          (0xFFUL)
#define I2C_RX_FIFO_THRES_RX_TL(N)                                            (((N)<<0)&0xFFUL)


//MACROS of register TX_FIFO_THRES
#define I2C_TX_FIFO_THRES_TX_TL_MASK                                          (0xFFUL)
#define I2C_TX_FIFO_THRES_TX_TL(N)                                            (((N)<<0)&0xFFUL)


//MACROS of register CLR_CI_INT
#define I2C_CLR_CI_INT_CLR_INTR                                               (1<<0)


//MACROS of register CLR_RX_UNDER
#define I2C_CLR_RX_UNDER_CLR_RX_UNDER                                         (1<<0)


//MACROS of register CLR_RX_OVER
#define I2C_CLR_RX_OVER_CLR_RX_OVER                                           (1<<0)


//MACROS of register CLR_TX_OVER
#define I2C_CLR_TX_OVER_CLR_TX_OVER                                           (1<<0)


//MACROS of register CLR_RD_REQ
#define I2C_CLR_RD_REQ_CLR_RD_REQ                                             (1<<0)


//MACROS of register CLR_TX_ABRT
#define I2C_CLR_TX_ABRT_CLR_TX_ABRT                                           (1<<0)


//MACROS of register CLR_RX_DONE
#define I2C_CLR_RX_DONE_CLR_RX_DONE                                           (1<<0)


//MACROS of register CLR_ACTIVITY
#define I2C_CLR_ACTIVITY_CLR_ACTIVITY                                         (1<<0)


//MACROS of register CLR_STOP_DET
#define I2C_CLR_STOP_DET_CLR_STOP_DET                                         (1<<0)


//MACROS of register CLR_START_DET
#define I2C_CLR_START_DET_CLR_START_DET                                       (1<<0)


//MACROS of register CLR_GEN_CALL
#define I2C_CLR_GEN_CALL_CLR_GEN_CALL                                         (1<<0)


//MACROS of register ENABLE
#define I2C_ENABLE_SMBUS_ALERT_EN                                             (1<<18)
#define I2C_ENABLE_SMBUS_SUSPEND_EN                                           (1<<17)
#define I2C_ENABLE_SMBUS_CLK_RESET                                            (1<<16)
#define I2C_ENABLE_SDA_STUCK_RECOVERY_ENABLE                                  (1<<3)
#define I2C_ENABLE_TX_CMD_BLOCK                                               (1<<2)
#define I2C_ENABLE_ABORT                                                      (1<<1)
#define I2C_ENABLE_ENABLE                                                     (1<<0)


//MACROS of register STATUS
#define I2C_STATUS_SMBUS_ALERT_STATUS                                         (1<<20)
#define I2C_STATUS_SMBUS_SUSPEND_STATUS                                       (1<<19)
#define I2C_STATUS_SMBUS_SLAVE_ADDR_RESOLVED                                  (1<<18)
#define I2C_STATUS_SMBUS_SLAVE_ADDR_VALID                                     (1<<17)
#define I2C_STATUS_SMBUS_QUICK_CMD_BIT                                        (1<<16)
#define I2C_STATUS_SDA_STUCK_NOT_RECOVERED                                    (1<<11)
#define I2C_STATUS_SLV_HOLD_RX_FIFO_FULL                                      (1<<10)
#define I2C_STATUS_SLV_HOLD_TX_FIFO_EMPTY                                     (1<<9)
#define I2C_STATUS_MST_HOLD_RX_FIFO_FULL                                      (1<<8)
#define I2C_STATUS_MST_HOLD_TX_FIFO_EMPTY                                     (1<<7)
#define I2C_STATUS_SLV_ACTIVITY                                               (1<<6)
#define I2C_STATUS_MST_ACTIVITY                                               (1<<5)
#define I2C_STATUS_RFF                                                        (1<<4)
#define I2C_STATUS_RFNE                                                       (1<<3)
#define I2C_STATUS_TFE                                                        (1<<2)
#define I2C_STATUS_TFNF                                                       (1<<1)
#define I2C_STATUS_ACTIVITY                                                   (1<<0)


//MACROS of register TX_FIFO_LVL
#define I2C_TX_FIFO_LVL_CLR_RX_DONE_MASK                                      (0xFUL)
#define I2C_TX_FIFO_LVL_CLR_RX_DONE(N)                                        (((N)<<0)&0xFUL)


//MACROS of register RX_FIFO_LVL
#define I2C_RX_FIFO_LVL_CLR_RX_DONE_MASK                                      (0xFUL)
#define I2C_RX_FIFO_LVL_CLR_RX_DONE(N)                                        (((N)<<0)&0xFUL)


//MACROS of register SDA_HOLD
#define I2C_SDA_HOLD_IC_SDA_RX_HOLD_MASK                                      (0xFF0000UL)
#define I2C_SDA_HOLD_IC_SDA_RX_HOLD(N)                                        (((N)<<16)&0xFF0000UL)
#define I2C_SDA_HOLD_IC_SDA_TX_HOLD_MASK                                      (0xFFFFUL)
#define I2C_SDA_HOLD_IC_SDA_TX_HOLD(N)                                        (((N)<<0)&0xFFFFUL)


//MACROS of register TX_ABRT_SOURCE
#define I2C_TX_ABRT_SOURCE_TX_FLUSH_CNT_MASK                                  (0xFF800000UL)
#define I2C_TX_ABRT_SOURCE_TX_FLUSH_CNT(N)                                    (((N)<<23)&0xFF800000UL)
#define I2C_TX_ABRT_SOURCE_ABRT_DEVICE_WRITE                                  (1<<20)
#define I2C_TX_ABRT_SOURCE_ABRT_DEVICE_SLVADDR_NOACK                          (1<<19)
#define I2C_TX_ABRT_SOURCE_ABRT_DEVICE_NOACK                                  (1<<18)
#define I2C_TX_ABRT_SOURCE_ABRT_SDA_STUCK_AT_LOW                              (1<<17)
#define I2C_TX_ABRT_SOURCE_ABRT_USER_ABRT                                     (1<<16)
#define I2C_TX_ABRT_SOURCE_ABRT_SLVRD_INTX                                    (1<<15)
#define I2C_TX_ABRT_SOURCE_ABRT_SLV_ARBLOST                                   (1<<14)
#define I2C_TX_ABRT_SOURCE_ABRT_SLVFLUSH_TXFIFO                               (1<<13)
#define I2C_TX_ABRT_SOURCE_ARB_LOST                                           (1<<12)
#define I2C_TX_ABRT_SOURCE_ABRT_MASTER_DIS                                    (1<<11)
#define I2C_TX_ABRT_SOURCE_ABRT_10B_RD_NORSTRT                                (1<<10)
#define I2C_TX_ABRT_SOURCE_ABRT_SBYTE_NORSTRT                                 (1<<9)
#define I2C_TX_ABRT_SOURCE_ABRT_HS_NORSTRT                                    (1<<8)
#define I2C_TX_ABRT_SOURCE_ABRT_SBYTE_ACKDET                                  (1<<7)
#define I2C_TX_ABRT_SOURCE_ABRT_HS_ACKDET                                     (1<<6)
#define I2C_TX_ABRT_SOURCE_ABRT_GCALL_READ                                    (1<<5)
#define I2C_TX_ABRT_SOURCE_ABRT_GCALL_NOACK                                   (1<<4)
#define I2C_TX_ABRT_SOURCE_ABRT_TXDATA_NOACK                                  (1<<3)
#define I2C_TX_ABRT_SOURCE_ABRT_10ADDR2_NOACK                                 (1<<2)
#define I2C_TX_ABRT_SOURCE_ABRT_10ADDR1_NOACK                                 (1<<1)
#define I2C_TX_ABRT_SOURCE_ABRT_7B_ADDR_NOACK                                 (1<<0)


//MACROS of register GEN_SLV_NACK
#define I2C_GEN_SLV_NACK_NACK                                                 (1<<0)


//MACROS of register DMA_CTRL
#define I2C_DMA_CTRL_TDMAE                                                    (1<<1)
#define I2C_DMA_CTRL_RDMAE                                                    (1<<0)


//MACROS of register DMA_TX_DL
#define I2C_DMA_TX_DL_DMATDL_MASK                                             (0x7UL)
#define I2C_DMA_TX_DL_DMATDL(N)                                               (((N)<<0)&0x7UL)


//MACROS of register DMA_RX_DL
#define I2C_DMA_RX_DL_DMARDL_MASK                                             (0x7UL)
#define I2C_DMA_RX_DL_DMARDL(N)                                               (((N)<<0)&0x7UL)


//MACROS of register SDA_SETUP
#define I2C_SDA_SETUP_SDA_SETUP_MASK                                          (0xFFUL)
#define I2C_SDA_SETUP_SDA_SETUP(N)                                            (((N)<<0)&0xFFUL)


//MACROS of register ACK_GEN_CALL
#define I2C_ACK_GEN_CALL_ACK_GEN_CALL                                         (1<<0)


//MACROS of register ENABLE_STATUS
#define I2C_ENABLE_STATUS_SLV_RX_DATA_LOST                                    (1<<2)
#define I2C_ENABLE_STATUS_SLV_DISABLED_WHILE_BUSY                             (1<<1)
#define I2C_ENABLE_STATUS_IC_EN                                               (1<<0)


//MACROS of register FS_SPKLEN
#define I2C_FS_SPKLEN_IC_FS_SPKLEN_MASK                                       (0xFFUL)
#define I2C_FS_SPKLEN_IC_FS_SPKLEN(N)                                         (((N)<<0)&0xFFUL)


//MACROS of register COMP_PARAM_1
#define I2C_COMP_PARAM_1_TX_BUFFER_DEPTH_MASK                                 (0xFF0000UL)
#define I2C_COMP_PARAM_1_TX_BUFFER_DEPTH(N)                                   (((N)<<16)&0xFF0000UL)
#define I2C_COMP_PARAM_1_RX_BUFFER_DEPTH_MASK                                 (0xFF00UL)
#define I2C_COMP_PARAM_1_RX_BUFFER_DEPTH(N)                                   (((N)<<8)&0xFF00UL)
#define I2C_COMP_PARAM_1_ADD_ENCODED_PARAMS                                   (1<<7)
#define I2C_COMP_PARAM_1_IC_CON                                               (1<<6)
#define I2C_COMP_PARAM_1_INTR_IO                                              (1<<5)
#define I2C_COMP_PARAM_1_HC_COUNT_VALUES                                      (1<<4)
#define I2C_COMP_PARAM_1_MAX_SPEED_MODE_MASK                                  (0xCUL)
#define I2C_COMP_PARAM_1_MAX_SPEED_MODE(N)                                    (((N)<<2)&0xCUL)
#define I2C_COMP_PARAM_1_APB_DATA_WIDTH_MASK                                  (0x3UL)
#define I2C_COMP_PARAM_1_APB_DATA_WIDTH(N)                                    (((N)<<0)&0x3UL)


//MACROS of register COMP_VERSION
#define I2C_COMP_VERSION_IC_COMP_VERSION_MASK                                 (0xFFFFFFFFUL)
#define I2C_COMP_VERSION_IC_COMP_VERSION(N)                                   (((N)<<0)&0xFFFFFFFFUL)


//MACROS of register COMP_TYPE
#define I2C_COMP_TYPE_IC_COMP_TYPE_MASK                                       (0xFFFFFFFFUL)
#define I2C_COMP_TYPE_IC_COMP_TYPE(N)                                         (((N)<<0)&0xFFFFFFFFUL)



//ctrl, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  master_mode                             :1; /*[0], RW, 1'h0, This bit controls whether the DW_apb_i2c master is enabled. 
                                                          0: master disabled
                                                          1: master enabled
                                                          Reset value: IC_MASTER_MODE configuration parameter
                                                          NOTE: Software should ensure that if this bit is written with 
                                                          ?1,? then bit 6 should also be written with a ?1?.*/
        uint32_t  speed                                   :2; /*[2:1], RW, 2'h2, These bits control at which speed the DW_apb_i2c operates. 
                                                          Hardware protects against illegal values being programmed 
                                                          by software. register These bits must be programmed 
                                                          appropriately for slave mode also, as it is used to capture 
                                                          correct value of spike filter as per the speed mode.
                                                          This register should be programmed only with a value in the 
                                                          range of 1 to IC_MAX_SPEED_MODE; otherwise, hardware 
                                                          updates this register with the value of 
                                                          IC_MAX_SPEED_MODE.
                                                           1: standard mode (0 to 100 Kb/s) 
                                                           2: fast mode (? 400 Kb/s) or fast mode plus (? 1000 Kb/s)
                                                           3: high speed mode (? 3.4 Mb/s)
                                                          NOTE: This field is not applicable in Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          Reset value: IC_MAX_SPEED_MODE configuration*/
        uint32_t  ic_10bitaddr_slave                      :1; /*[3], RW, 1'h0, When acting as a slave, this bit controls whether the 
                                                          DW_apb_i2c responds to 7- or 10-bit addresses.
                                                          0: 7-bit addressing. The DW_apb_i2c ignores transactions 
                                                          that involve 10-bit addressing; for 7-bit addressing, only the 
                                                          lower 7 bits of the IC_SAR register are compared.
                                                          1: 10-bit addressing. The DW_apb_i2c responds to only 
                                                          10-bit addressing transfers that match the full 10 bits of the 
                                                          IC_SAR register.
                                                          Reset value: IC_10BITADDR_SLAVE configuration 
                                                          parameter*/
        uint32_t  ic_10bitaddr_master                     :1; /*[4], RW, 1'h0, If the I2C_DYNAMIC_TAR_UPDATE configuration parameter 
                                                          is set to ?No? (0), this bit is named IC_10BITADDR_MASTER
                                                          and controls whether the DW_apb_i2c starts its transfers in 7- 
                                                          or 10-bit addressing mode when acting as a master.
                                                          If I2C_DYNAMIC_TAR_UPDATE is set to ?Yes? (1), the 
                                                          function of this bit is handled by bit 12 of IC_TAR register, and 
                                                          becomes a read-only copy called 
                                                          IC_10BITADDR_MASTER_rd_only.
                                                          0: 7-bit addressing
                                                          1: 10-bit addressing
                                                          Dependencies: If I2C_DYNAMIC_TAR_UPDATE = 1, then 
                                                          this bit is read-only. If I2C_DYNAMIC_TAR_UPDATE = 0, 
                                                          then this bit can be read or write.
                                                          Reset value: IC_10BITADDR_MASTER configuration 
                                                          parameter*/
        uint32_t  ic_restart_en                           :1; /*[5], RW, 1'h0, Determines whether RESTART conditions may be sent when 
                                                          acting as a master. Some older slaves do not support 
                                                          handling RESTART conditions; however, RESTART 
                                                          conditions are used in several DW_apb_i2c operations.
                                                          0: disable
                                                          1: enable
                                                          When the RESTART is disabled, the DW_apb_i2c master is 
                                                          incapable of performing the following functions:
                                                           Sending a START BYTE
                                                           Performing any high-speed mode operation
                                                           Performing direction changes in combined format mode
                                                           Performing a read operation with a 10-bit address
                                                          By replacing RESTART condition followed by a STOP and a 
                                                          subsequent START condition, split operations are broken 
                                                          down into multiple DW_apb_i2c transfers. If the above 
                                                          operations are performed, it will result in setting bit 6 
                                                          (TX_ABRT) of the IC_RAW_INTR_STAT register.
                                                          Reset value: IC_RESTART_EN configuration parameter*/
        uint32_t  ic_slave_disable                        :1; /*[6], RW, 1'h0, This bit controls whether I2C has its slave disabled, which 
                                                          means once the presetn signal is applied, then this bit takes 
                                                          on the value of the configuration parameter 
                                                          IC_SLAVE_DISABLE. You have the choice of having the 
                                                          slave enabled or disabled after reset is applied, which means 
                                                          software does not have to configure the slave. By default, the 
                                                          slave is always enabled (in reset state as well). If you need to 
                                                          disable it after reset, set this bit to 1.
                                                          If this bit is set (slave is disabled), DW_apb_i2c functions only 
                                                          as a master and does not perform any action that requires a 
                                                          slave.
                                                          0: slave is enabled
                                                          1: slave is disabled
                                                          Reset value: IC_SLAVE_DISABLE configuration parameter
                                                          NOTE: Software should ensure that if this bit is written with 
                                                          ?0,? then bit 0 should also be written with a ?0?.*/
        uint32_t  stop_det_ifaddressed                    :1; /*[7], RW, 1'h0, In slave mode:
                                                          1?b1 ? issues the STOP_DET interrupt only when it is 
                                                          addressed.
                                                          1?b0 ? issues the STOP_DET irrespective of whether it?s 
                                                          addressed or not.
                                                          Dependencies: This register bit value is applicable in the 
                                                          slave mode only (MASTER_MODE = 1?b0)
                                                          Reset value: 1?b0
                                                          NOTE: During a general call address, this slave does not 
                                                          issue the STOP_DET interrupt if 
                                                          STOP_DET_IF_ADDRESSED = 1?b1, even if the slave 
                                                          responds to the general call address by generating ACK.
                                                          The STOP_DET interrupt is generated only when the 
                                                          transmitted address matches the slave address (SAR).*/
        uint32_t  tx_empty_ctrl                           :1; /*[8], RW, 1'h0, This bit controls the generation of the TX_EMPTY interrupt, 
                                                          as described in the IC_RAW_INTR_STAT register.
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :23; /*[31:9], RO, 23'h0, */
    }b;
}i2c_ctrl_t;


//tgt_addr, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ic_tar                                  :10; /*[9:0], RW, 10'h0, This is the target address for any master transaction. When 
                                                          transmitting a General Call, these bits are ignored. To generate a 
                                                          START BYTE, the CPU needs to write only once into these bits. 
                                                          Reset value: IC_DEFAULT_TAR_SLAVE_ADDR configuration 
                                                          parameter
                                                          If the IC_TAR and IC_SAR are the same, loopback exists but the 
                                                          FIFOs are shared between master and slave, so full loopback is not 
                                                          feasible. Only one direction loopback mode is supported (simplex), 
                                                          not duplex. A master cannot transmit to itself; it can transmit to only 
                                                          a slave.*/
        uint32_t  gc_or_start                             :1; /*[10], RW, 1'h0, If bit 11 (SPECIAL) is set to 1 and bit 13 (Device-ID) is set to 0, then 
                                                          this bit indicates whether a General Call or START byte command is 
                                                          to be performed by the DW_apb_i2c.
                                                           0: General Call Address ? after issuing a General Call, only 
                                                          writes may be performed. Attempting to issue a read command 
                                                          results in setting bit 6 (TX_ABRT) of the IC_RAW_INTR_STAT
                                                          register. The DW_apb_i2c remains in General Call mode until 
                                                          the SPECIAL bit value (bit 11) is cleared.
                                                           1: START BYTE
                                                          Reset value: 0x0*/
        uint32_t  special                                 :1; /*[11], RW, 1'b0, This bit indicates whether software performs a Device-ID, General 
                                                          Call or START BYTE command.
                                                           0: ignore bit 10 GC_OR_START and use IC_TAR normally
                                                           1: perform special I2C command as specified in Device-ID or 
                                                          GC_OR_START bit
                                                          Reset value: 0x0*/
        uint32_t  reserved1                               :1; /*[12], RW, 1'h0, */
        uint32_t  device_id                               :1; /*[13], RW, 1'h0, If bit 11 (SPECIAL) is set to 1, then this bit indicates whether a 
                                                          Device-ID of a particular slave mentioned in IC_TAR[6:0] is to be 
                                                          performed by the DW_apb_i2c Master.
                                                          0: Device-ID is not performed and checks ic_tar[10] to perform 
                                                          either general call or START byte command.
                                                          1: Device-ID transfer is performed and bytes based on the 
                                                          number of read commands in the Tx-FIFO are received from the 
                                                          targeted slave and put in the Rx-FIFO.
                                                          Dependencies: This field is not applicable in Ultra-Fast speed 
                                                          mode ( IC_ULTRA_FAST_MODE=1)
                                                          Reset Value: 0x0*/
        uint32_t  reserved0                               :18; /*[31:14], RW, 18'h0, */
    }b;
}i2c_tgt_addr_t;


//slave_addr, offset:0x8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ic_sar                                  :10; /*[9:0], RW, 10'h0, The IC_SAR holds the slave address when the I2C is operating as a slave. For 7-bit 
                                                          addressing, only IC_SAR[6:0] is used.
                                                          This register can be written only when the I2C interface is disabled, which corresponds 
                                                          to IC_ENABLE[0] being set to 0. Writes at other times have no effect.
                                                          NOTE: The default values cannot be any of the reserved address locations: that is, 
                                                          0x00 to 0x07, or 0x78 to 0x7f. The correct operation of the device is not guaranteed if 
                                                          you program the IC_SAR or IC_TAR to a reserved value. Refer to Table 3-1 on page 
                                                          44 for a complete list of these reserved values.
                                                          Reset value: IC_DEFAULT_SLAVE_ADDR configuration parameter*/
        uint32_t  reserved0                               :22; /*[31:10], NA, 22'h0, */
    }b;
}i2c_slave_addr_t;


//data_cmd, offset:0x10
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  dat                                     :8; /*[7:0], RW, 8'h0, This register contains the data to be transmitted or received on the I2C bus. 
                                                          If you are writing to this register and want to perform a read, bits 7:0 (DAT) 
                                                          are ignored by the DW_apb_i2c. However, when you read this register, 
                                                          these bits return the value of data received on the DW_apb_i2c interface. 
                                                          Reset value: 0x0*/
        uint32_t  cmd                                     :1; /*[8], W, 1'h0, This bit controls whether a read or a write is performed. This bit does not 
                                                          control the direction when the DW_apb_i2c acts as a slave. It controls only 
                                                          the direction when it acts as a master.
                                                           1 = Read
                                                           0 = Write
                                                          When a command is entered in the TX FIFO, this bit distinguishes the write 
                                                          and read commands. In slave-receiver mode, this bit is a ?don?t care? 
                                                          because writes to this register are not required. In slave-transmitter mode, a 
                                                          ?0? indicates that the data in IC_DATA_CMD is to be transmitted.
                                                          When programming this bit, you should remember the following: attempting 
                                                          to perform a read operation after a General Call command has been sent 
                                                          results in a TX_ABRT interrupt (bit 6 of the IC_RAW_INTR_STAT register), 
                                                          unless bit 11 (SPECIAL) in the IC_TAR register has been cleared.
                                                          If a ?1? is written to this bit after receiving a RD_REQ interrupt, then a 
                                                          TX_ABRT interrupt occurs.
                                                          Dependencies: This field is not applicable in Ultra-Fast speed mode ( 
                                                          IC_ULTRA_FAST_MODE=1)
                                                          Reset value: 0x0*/
        uint32_t  stop                                    :1; /*[9], W, 1'h0,  This bit controls whether a STOP is issued after the byte is sent or received. 
                                                          This bit is available only if IC_EMPTYFIFO_HOLD_MASTER_EN is 
                                                          configured to 1.
                                                           1 ? STOP is issued after this byte, regardless of whether or not the 
                                                          Tx FIFO is empty. If the Tx FIFO is not empty, the master immediately 
                                                          tries to start a new transfer by issuing a START and arbitrating for the 
                                                          bus.
                                                           0 ? STOP is not issued after this byte, regardless of whether or not the 
                                                          Tx FIFO is empty. If the Tx FIFO is not empty, the master continues the 
                                                          current transfer by sending/receiving data bytes according to the value of 
                                                          the CMD bit. If the Tx FIFO is empty, the master holds the SCL line low 
                                                          and stalls the bus until a new command is available in the Tx FIFO*/
        uint32_t  restart                                 :1; /*[10], W, 1'h0, This bit controls whether a RESTART is issued before the byte is sent or 
                                                          received. This bit is available only if IC_EMPTYFIFO_HOLD_MASTER_EN 
                                                          is configured to 1.
                                                           1 ? If IC_RESTART_EN is 1, a RESTART is issued before the data is 
                                                          sent/received (according to the value of CMD), regardless of whether or 
                                                          not the transfer direction is changing from the previous command; if 
                                                          IC_RESTART_EN is 0, a STOP followed by a START is issued instead.
                                                           0 ? If IC_RESTART_EN is 1, a RESTART is issued only if the transfer 
                                                          direction is changing from the previous command; if IC_RESTART_EN 
                                                          is 0, a STOP followed by a START is issued instead.*/
        uint32_t  first_data_byte                         :1; /*[11], R, 1'h0, Indicates the first data byte received after the address phase for receive 
                                                          transfer in Master receiver or Slave receiver mode.
                                                          Reset value: 0x0
                                                          Dependencies: This Register bit value is applicable only when 
                                                          FIRST_DATA_BYTE_STATUS=1.
                                                          Note: In case of APB_DATA_WIDTH=8:
                                                          1. You must perform two APB Reads to IC_DATA_CMD to get status on 11 
                                                          bit.
                                                          2. To read the 11 bit, you must perform the first data byte read [7:0] (offset 
                                                          0x10) and then perform the second read[15:8](offset 0x11) to know the 
                                                          status of 11 bit (whether the data received in previous read is a first data 
                                                          byte).
                                                          3. The 11th bit is an optional read field. You can ignore 2nd byte read [15:8] 
                                                          (offset 0x11) if not interested in the FIRST_DATA_BYTE status.*/
        uint32_t  reserved0                               :20; /*[31:12], NA, 20'h0, */
    }b;
}i2c_data_cmd_t;


//scl_clk_hi, offset:0x14
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ic_ss_scl_hcnt                          :16; /*[15:0], RW, 16'h1, This register must be set before any I2C bus transaction can take place to 
                                                          ensure proper I/O timing. This register sets the SCL clock high-period count 
                                                          for standard speed. For more information, refer to ?IC_CLK Frequency 
                                                          Configuration? on page 79.
                                                          This register can be written only when the I2C interface is disabled which 
                                                          corresponds to IC_ENABLE[0] being set to 0. Writes at other times have no 
                                                          effect.
                                                          The minimum valid value is 6; hardware prevents values less than this being 
                                                          written, and if attempted results in 6 being set. For designs with 
                                                          APB_DATA_WIDTH = 8, the order of programming is important to ensure the 
                                                          correct operation of the DW_apb_i2c. The lower byte must be programmed 
                                                          first. Then the upper byte is programmed.
                                                          When the configuration parameter IC_HC_COUNT_VALUES is set to 1, this 
                                                          register is read only.
                                                          NOTE: This register must not be programmed to a value higher than 65525, 
                                                          because DW_apb_i2c uses a 16-bit counter to flag an I2C bus idle condition 
                                                          when this counter reaches a value of IC_SS_SCL_HCNT + 10.
                                                          Reset value: IC_SS_SCL_HIGH_COUNT configuration parameter*/
        uint32_t  reserved0                               :16; /*[31:16], NA, 16'h0, */
    }b;
}i2c_scl_clk_hi_t;


//scl_clk_low, offset:0x18
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ic_ss_scl_lcnt                          :16; /*[15:0], RW, 16'h0, This register must be set before any I2C bus transaction can take place to 
                                                          ensure proper I/O timing. This register sets the SCL clock low period count 
                                                          for standard speed. For more information, refer to ?IC_CLK Frequency 
                                                          Configuration? on page 79.
                                                          This register can be written only when the I2C interface is disabled which 
                                                          corresponds to IC_ENABLE[0] being set to 0. Writes at other times have no 
                                                          effect.
                                                          The minimum valid value is 8; hardware prevents values less than this being 
                                                          written, and if attempted, results in 8 being set. For designs with 
                                                          APB_DATA_WIDTH = 8, the order of programming is important to ensure the 
                                                          correct operation of DW_apb_i2c. The lower byte must be programmed first, 
                                                          and then the upper byte is programmed.
                                                          When the configuration parameter IC_HC_COUNT_VALUES is set to 1, this 
                                                          register is read only.
                                                          Reset value: IC_SS_SCL_LOW_COUNT configuration parameter*/
        uint32_t  reserved0                               :16; /*[31:16], NA, 16'h0, */
    }b;
}i2c_scl_clk_low_t;


//fast_scl_clk_hi, offset:0x1c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ic_fs_scl_hcnt                          :16; /*[15:0], WOS, 16'h0, This register must be set before any I2C bus transaction can take place to 
                                                          ensure proper I/O timing. This register sets the SCL clock high-period count 
                                                          for fast mode or fast mode plus. It is used in high-speed mode to send the 
                                                          Master Code and START BYTE or General CALL. For more information, 
                                                          refer to ?IC_CLK Frequency Configuration? on page 79.
                                                          This register goes away and becomes read-only returning 0s if 
                                                          IC_MAX_SPEED_MODE = standard. This register can be written only when 
                                                          the I2C interface is disabled, which corresponds to IC_ENABLE[0] being set 
                                                          to 0. Writes at other times have no effect.
                                                          The minimum valid value is 6; hardware prevents values less than this being 
                                                          written, and if attempted results in 6 being set. For designs with 
                                                          APB_DATA_WIDTH == 8 the order of programming is important to ensure 
                                                          the correct operation of the DW_apb_i2c. The lower byte must be 
                                                          programmed first. Then the upper byte is programmed.
                                                          When the configuration parameter IC_HC_COUNT_VALUES is set to 1, this 
                                                          register is read only.
                                                          Reset value: IC_FS_SCL_HIGH_COUNT configuration parameter*/
        uint32_t  reserved0                               :16; /*[31:16], RO, 16'h0, */
    }b;
}i2c_fast_scl_clk_hi_t;


//fast_scl_clk_low, offset:0x20
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ic_fs_scl_lcnt                          :16; /*[15:0], RW, 16'h0, This register must be set before any I2C bus transaction can take place to 
                                                          ensure proper I/O timing. This register sets the SCL clock low period count 
                                                          for fast mode or fast mode plus. It is used in high-speed mode to send the 
                                                          Master Code and START BYTE or General CALL. For more information, refer 
                                                          to ?IC_CLK Frequency Configuration? on page 79.
                                                          This register goes away and becomes read-only returning 0s if 
                                                          IC_MAX_SPEED_MODE = standard.
                                                          This register can be written only when the I2C interface is disabled, which 
                                                          corresponds to IC_ENABLE[0] being set to 0. Writes at other times have no 
                                                          effect.
                                                          The minimum valid value is 8; hardware prevents values less than this being 
                                                          written, and if attempted results in 8 being set. For designs with 
                                                          APB_DATA_WIDTH = 8 the order of programming is important to ensure the 
                                                          correct operation of the DW_apb_i2c. The lower byte must be programmed 
                                                          first. Then the upper byte is programmed. If the value is less than 8 then the 
                                                          count value gets changed to 8.
                                                          When the configuration parameter IC_HC_COUNT_VALUES is set to 1, this 
                                                          register is read only.
                                                          Reset value: IC_FS_SCL_LOW_COUNT configuration parameter*/
        uint32_t  reserved0                               :16; /*[31:16], NA, 16'h0, */
    }b;
}i2c_fast_scl_clk_low_t;


//int_status, offset:0x2c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  r_rx_under                              :1; /*[0], RO, 1'h0, */
        uint32_t  r_rx_over                               :1; /*[1], RO, 1'h0, */
        uint32_t  r_rx_full                               :1; /*[2], RO, 1'h0, */
        uint32_t  r_tx_over                               :1; /*[3], RO, 1'h0, */
        uint32_t  r_tx_empty                              :1; /*[4], RO, 1'h0, */
        uint32_t  r_rd_req                                :1; /*[5], RO, 1'h0, */
        uint32_t  r_tx_abrt                               :1; /*[6], RO, 1'h0, */
        uint32_t  r_rx_done                               :1; /*[7], RO, 1'h0, */
        uint32_t  r_activity                              :1; /*[8], RO, 1'h0, */
        uint32_t  r_stop_det                              :1; /*[9], RO, 1'h0, */
        uint32_t  r_start_det                             :1; /*[10], RO, 1'h0, */
        uint32_t  r_gen_call                              :1; /*[11], RO, 1'h0, */
        uint32_t  r_restart_det                           :1; /*[12], RO, 1'h0, */
        uint32_t  r_mst_on_hold                           :1; /*[13], RO, 1'h0, See ?IC_RAW_INTR_STAT? on page 186 for a detailed description of this bit.
                                                          Reset value: 0x0*/
        uint32_t  r_scl_stuck_at_low                      :1; /*[14], RO, 1'h0, See IC_RAW_INTR_STAT for a detailed description of this bit.
                                                          Dependencies: This field is not applicable in Ultra-Fast speed mode ( 
                                                          IC_ULTRA_FAST_MODE=1).
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :17; /*[31:15], NA, 17'h0, */
    }b;
}i2c_int_status_t;


//int_msk, offset:0x30
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  m_rx_under                              :1; /*[0], RW, 1'h1, */
        uint32_t  m_rx_over                               :1; /*[1], RW, 1'h1, */
        uint32_t  m_rx_full                               :1; /*[2], RW, 1'h1, */
        uint32_t  m_tx_over                               :1; /*[3], RW, 1'h1, */
        uint32_t  m_tx_empty                              :1; /*[4], RW, 1'h1, */
        uint32_t  m_rd_req                                :1; /*[5], RW, 1'h1, */
        uint32_t  m_tx_abrt                               :1; /*[6], RW, 1'h1, */
        uint32_t  m_rx_done                               :1; /*[7], RW, 1'h1, */
        uint32_t  m_activity                              :1; /*[8], RW, 1'h0, */
        uint32_t  m_stop_det                              :1; /*[9], RW, 1'h0, */
        uint32_t  m_start_det                             :1; /*[10], RW, 1'h0, */
        uint32_t  m_gen_call                              :1; /*[11], RW, 1'h1, */
        uint32_t  reserved0                               :20; /*[31:12], NA, 20'h0, */
    }b;
}i2c_int_msk_t;


//raw_int_status, offset:0x34
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  rx_under                                :1; /*[0], RO, 1'h0, Set if the processor attempts to read the receive buffer when it is empty by 
                                                          reading from the IC_DATA_CMD register. If the module is disabled 
                                                          (IC_ENABLE[0]=0), this bit keeps its level until the master or slave state 
                                                          machines go into idle, and when ic_en goes to 0, this interrupt is cleared.
                                                          Reset value: 0x0*/
        uint32_t  rx_over                                 :1; /*[1], RO, 1'h0, Set if the receive buffer is completely filled to IC_RX_BUFFER_DEPTH and 
                                                          an additional byte is received from an external I2C device. The DW_apb_i2c 
                                                          acknowledges this, but any data bytes received after the FIFO is full are lost. If 
                                                          the module is disabled (IC_ENABLE[0]=0), this bit keeps its level until the 
                                                          master or slave state machines go into idle, and when ic_en goes to 0, this 
                                                          interrupt is cleared.
                                                          NOTE: If the configuration parameter IC_RX_FULL_HLD_BUS_EN is enabled 
                                                          and bit 9 of the IC_CON register (RX_FIFO_FULL_HLD_CTRL) is 
                                                          programmed to HIGH, then the RX_OVER interrupt never occurs, because the 
                                                          Rx FIFO never overflows.
                                                          Reset value: 0x0*/
        uint32_t  rx_full                                 :1; /*[2], RO, 1'h0, Set when the receive buffer reaches or goes above the RX_TL threshold in the 
                                                          IC_RX_TL register. It is automatically cleared by hardware when buffer level 
                                                          goes below the threshold. If the module is disabled (IC_ENABLE[0]=0), the 
                                                          RX FIFO is flushed and held in reset; therefore the RX FIFO is not full. So this 
                                                          bit is cleared once IC_ENABLE[0] is set to 0, regardless of the activity that 
                                                          continues.
                                                          Reset value: 0x0*/
        uint32_t  tx_over                                 :1; /*[3], RO, 1'h0, Set during transmit if the transmit buffer is filled to IC_TX_BUFFER_DEPTH 
                                                          and the processor attempts to issue another I2C command by writing to the 
                                                          IC_DATA_CMD register. When the module is disabled, this bit keeps its level 
                                                          until the master or slave state machines go into idle, and when ic_en goes to 
                                                          0, this interrupt is cleared.
                                                          Reset value: 0x0*/
        uint32_t  tx_empty                                :1; /*[4], RO, 1'h0, The behavior of the TX_EMPTY interrupt status differs based on the 
                                                          TX_EMPTY_CTRL selection in the IC_CON register.
                                                          When TX_EMPTY_CTRL = 0:
                                                          This bit is set to 1 when the transmit buffer is at or below the threshold 
                                                          value set in the IC_TX_TL register.
                                                          When TX_EMPTY_CTRL = 1:
                                                          This bit is set to 1 when the transmit buffer is at or below the threshold 
                                                          value set in the IC_TX_TL register and the transmission of the 
                                                          address/data from the internal shift register for the most recently popped 
                                                          command is completed.
                                                          It is automatically cleared by hardware when the buffer level goes above the 
                                                          threshold. When IC_ENABLE[0] is set to 0, the TX FIFO is flushed and held in 
                                                          reset. There the TX FIFO looks like it has no data within it, so this bit is set 
                                                          to 1, provided there is activity in the master or slave state machines. When 
                                                          there is no longer any activity, then with ic_en=0, this bit is set to 0.
                                                          Reset value: 0x0*/
        uint32_t  rd_req                                  :1; /*[5], RO, 1'h0, This bit is set to 1 when DW_apb_i2c is acting as a slave and another I2C 
                                                          master is attempting to read data from DW_apb_i2c. The DW_apb_i2c holds 
                                                          the I2C bus in a wait state (SCL=0) until this interrupt is serviced, which means 
                                                          that the slave has been addressed by a remote master that is asking for data 
                                                          to be transferred. The processor must respond to this interrupt and then write 
                                                          the requested data to the IC_DATA_CMD register. This bit is set to 0 just after 
                                                          the processor reads the IC_CLR_RD_REQ register.
                                                          Dependencies: This field is not applicable in Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          Reset value: 0x0*/
        uint32_t  tx_abrt                                 :1; /*[6], RO, 1'h0, This bit indicates if DW_apb_i2c, as an I2C transmitter, is unable to complete 
                                                          the intended actions on the contents of the transmit FIFO. This situation can 
                                                          occur both as an I2C master or an I2C slave, and is referred to as a ?transmit 
                                                          abort?.
                                                          When this bit is set to 1, the IC_TX_ABRT_SOURCE register indicates the 
                                                          reason why the transmit abort takes places.
                                                          NOTE: The DW_apb_i2c flushes/resets/empties only the TX_FIFO whenever 
                                                          there is a transmit abort caused by any of the events tracked by the 
                                                          IC_TX_ABRT_SOURCE register. The Tx FIFO remains in this flushed state 
                                                          until the register IC_CLR_TX_ABRT is read. Once this read is performed, the 
                                                          Tx FIFO is then ready to accept more data bytes from the APB interface. RX 
                                                          FIFO is flushed because of TX_ABRT is controlled by the coreConsultant 
                                                          parameter IC_AVOID_RX_FIFO_FLUSH_ON_TX_ABRT.
                                                          Reset value: 0x0*/
        uint32_t  rx_done                                 :1; /*[7], RO, 1'h0, When the DW_apb_i2c is acting as a slave-transmitter, this bit is set to 1 if the 
                                                          master does not acknowledge a transmitted byte. This occurs on the last byte 
                                                          of the transmission, indicating that the transmission is done.
                                                          Dependencies: This field is not applicable in Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          Reset value: 0x0*/
        uint32_t  activity                                :1; /*[8], RO, 1'h0, This bit captures DW_apb_i2c activity and stays set until it is cleared. There 
                                                          are four ways to clear it: 
                                                           Disabling the DW_apb_i2c
                                                           Reading the IC_CLR_ACTIVITY register
                                                           Reading the IC_CLR_INTR register
                                                           System reset
                                                          Once this bit is set, it stays set unless one of the four methods is used to clear 
                                                          it. Even if the DW_apb_i2c module is idle, this bit remains set until cleared, 
                                                          indicating that there was activity on the bus.
                                                          Reset value: 0x0*/
        uint32_t  stop_det                                :1; /*[9], RO, 1'h0, Indicates whether a STOP condition has occurred on the I2C interface 
                                                          regardless of whether DW_apb_i2c is operating in slave or master mode.
                                                          In Slave Mode:
                                                          If IC_CON[7]=1'b1 (STOP_DET_IFADDRESSED), the STOP_DET 
                                                          interrupt is generated only if the slave is addressed.
                                                          Note: During a general call address, this slave does not issue a 
                                                          STOP_DET interrupt if STOP_DET_IF_ADDRESSED=1'b1, even if the 
                                                          slave responds to the general call address by generating ACK. The 
                                                          STOP_DET interrupt is generated only when the transmitted address 
                                                          matches the slave address (SAR).
                                                          If IC_CON[7]=1'b0 (STOP_DET_IFADDRESSED), the STOP_DET 
                                                          interrupt is issued irrespective of whether it is being addressed.
                                                          In Master Mode: If IC_CON[10]=1?b1 (STOP_DET_IF_MASTER_ACTIVE), the STOP_DET 
                                                          interrupt is issued only if the master is active. 
                                                          If IC_CON[10]=1?b0 (STOP_DET_IFADDRESSED), the STOP_DET 
                                                          interrupt is issued irrespective of whether the master is active.
                                                          Reset value: 0x0*/
        uint32_t  start_det                               :1; /*[10], RO, 1'h0, Indicates whether a START or RESTART condition has occurred on the I2C 
                                                          interface regardless of whether DW_apb_i2c is operating in slave or master 
                                                          mode.
                                                          Reset value: 0x0*/
        uint32_t  gen_call                                :1; /*[11], RO, 1'h0, Set only when a General Call address is received and it is acknowledged. It 
                                                          stays set until it is cleared either by disabling DW_apb_i2c or when the CPU 
                                                          reads bit 0 of the IC_CLR_GEN_CALL register. DW_apb_i2c stores the 
                                                          received data in the Rx buffer.
                                                          Reset value: 0x0*/
        uint32_t  restart_det                             :1; /*[12], RO, 1'h0, Indicates whether a RESTART condition has occurred on the I2C interface 
                                                          when DW_apb_i2c is operating in slave mode and the slave is the addressed 
                                                          slave.
                                                          Enabled only when IC_SLV_RESTART_DET_EN = 1
                                                          NOTE: However, in high-speed mode or during a START BYTE transfer, the 
                                                          RESTART comes before the address field as per the I2C protocol. In this case, 
                                                          the slave is not the addressed slave when the RESTART is issued, therefore 
                                                          DW_apb_i2c does not generate the RESTART_DET interrupt.
                                                          Reset value: 0x0*/
        uint32_t  m_mst_on_hold                           :1; /*[13], RO, 1'h0, This bit masks the R_MST_ON_HOLD interrupt bit in the IC_INTR_STAT
                                                          register.
                                                          Dependencies: If I2C_DYNAMIC_TAR_UPDATE = 1 and 
                                                          IC_EMPTYFIFO_HOLD_MASTER_EN = 1, then M_MST_ON_HOLD is 
                                                          read/write. Otherwise M_MST_ON_HOLD is read-only.
                                                          Reset value: 14?h8ff*/
        uint32_t  scl_stuck_at_low                        :1; /*[14], RO, 1'h1, Indicates whether the SCL Line is stuck at low for the 
                                                          IC_SCL_STUCK_LOW_TIMOUT number of ic_clk periods.
                                                          Enabled only when IC_BUS_CLEAR_FEATURE = 1
                                                          Dependencies: This field is not applicable in Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          Reset Value: 0x0*/
        uint32_t  reserved0                               :17; /*[31:15], NA, 17'h0, */
    }b;
}i2c_raw_int_status_t;


//rx_fifo_thres, offset:0x38
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  rx_tl                                   :8; /*[7:0], RW, 8'h0, This register must be set before any I2C bus  Receive FIFO Threshold Level
                                                          Controls the level of entries (or above) that triggers the RX_FULL interrupt (bit 2 in 
                                                          IC_RAW_INTR_STAT register). The valid range is 0-255, with the additional 
                                                          restriction that hardware does not allow this value to be set to a value larger than 
                                                          the depth of the buffer. If an attempt is made to do that, the actual value set will be 
                                                          the maximum depth of the buffer.
                                                          A value of 0 sets the threshold for 1 entry, and a value of 255 sets the threshold for 
                                                          256 entries.
                                                          Reset value: IC_RX_TL configuration parameter*/
        uint32_t  reserved0                               :24; /*[31:8], NA, 24'h0, */
    }b;
}i2c_rx_fifo_thres_t;


//tx_fifo_thres, offset:0x3c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  tx_tl                                   :8; /*[7:0], RW, 8'h0, This register must be set before any I2C bus  Receive FIFO Threshold Level
                                                          Controls the level of entries (or above) that triggers the RX_FULL interrupt (bit 2 in 
                                                          IC_RAW_INTR_STAT register). The valid range is 0-255, with the additional 
                                                          restriction that hardware does not allow this value to be set to a value larger than 
                                                          the depth of the buffer. If an attempt is made to do that, the actual value set will be 
                                                          the maximum depth of the buffer.
                                                          A value of 0 sets the threshold for 1 entry, and a value of 255 sets the threshold for 
                                                          256 entries.
                                                          Reset value: IC_RX_TL configuration parameter*/
        uint32_t  reserved0                               :24; /*[31:8], NA, 24'h0, */
    }b;
}i2c_tx_fifo_thres_t;


//clr_ci_int, offset:0x40
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  clr_intr                                :1; /*[0], RO, 1'h0, Read this register to clear the combined interrupt, all individual interrupts, and the 
                                                          IC_TX_ABRT_SOURCE register. This bit does not clear hardware clearable 
                                                          interrupts but software clearable interrupts. Refer to Bit 9 of the 
                                                          IC_TX_ABRT_SOURCE register for an exception to clearing 
                                                          IC_TX_ABRT_SOURCE.
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :31; /*[31:1], NA, 31'h0, */
    }b;
}i2c_clr_ci_int_t;


//clr_rx_under, offset:0x44
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  clr_rx_under                            :1; /*[0], RO, 1'h0, Read this register to clear the RX_UNDER interrupt (bit 0) of the 
                                                          IC_RAW_INTR_STAT register.
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :31; /*[31:1], NA, 31'h0, */
    }b;
}i2c_clr_rx_under_t;


//clr_rx_over, offset:0x48
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  clr_rx_over                             :1; /*[0], R, 1'h0, Read this register to clear the RX_OVER interrupt (bit 1) of the 
                                                          IC_RAW_INTR_STAT register.
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :31; /*[31:1], NA, 31'h0, */
    }b;
}i2c_clr_rx_over_t;


//clr_tx_over, offset:0x4c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  clr_tx_over                             :1; /*[0], R, 1'h0, Read this register to clear the TX_OVER interrupt (bit 3) of the 
                                                          IC_RAW_INTR_STAT register.
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :31; /*[31:1], NA, 31'h0, */
    }b;
}i2c_clr_tx_over_t;


//clr_rd_req, offset:0x50
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  clr_rd_req                              :1; /*[0], RO, 1'h0, Read this register to clear the RD_REQ interrupt (bit 5) of the 
                                                          IC_RAW_INTR_STAT register.
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :31; /*[31:1], NA, 31'h0, */
    }b;
}i2c_clr_rd_req_t;


//clr_tx_abrt, offset:0x54
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  clr_tx_abrt                             :1; /*[0], RO, 1'h0, Read this register to clear the TX_ABRT interrupt (bit 6) of the 
                                                          IC_RAW_INTR_STAT register, and the IC_TX_ABRT_SOURCE register.
                                                          This also releases the Tx FIFO from the flushed/reset state, allowing more 
                                                          writes to the Tx FIFO.
                                                          Refer to Bit 9 of the IC_TX_ABRT_SOURCE register for an exception to 
                                                          clearing IC_TX_ABRT_SOURCE.
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :31; /*[31:1], NA, 31'h0, */
    }b;
}i2c_clr_tx_abrt_t;


//clr_rx_done, offset:0x58
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  clr_rx_done                             :1; /*[0], RO, 1'h0, Read this register to clear the RX_DONE interrupt (bit 7) of the 
                                                          IC_RAW_INTR_STAT register.
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :31; /*[31:1], NA, 31'h0, */
    }b;
}i2c_clr_rx_done_t;


//clr_activity, offset:0x5c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  clr_activity                            :1; /*[0], RO, 1'h0, Reading this register clears the ACTIVITY interrupt if the I2C is not active 
                                                          anymore. If the I2C module is still active on the bus, the ACTIVITY interrupt 
                                                          bit continues to be set. It is automatically cleared by hardware if the module 
                                                          is disabled and if there is no further activity on the bus. The value read from 
                                                          this register to get status of the ACTIVITY interrupt (bit 8) of the 
                                                          IC_RAW_INTR_STAT register. 
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :31; /*[31:1], NA, 31'h0, */
    }b;
}i2c_clr_activity_t;


//clr_stop_det, offset:0x60
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  clr_stop_det                            :1; /*[0], R, 1'h0, Read this register to clear the STOP_DET interrupt (bit 9) of the 
                                                          IC_RAW_INTR_STAT register.
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :31; /*[31:1], NA, 31'h0, */
    }b;
}i2c_clr_stop_det_t;


//clr_start_det, offset:0x64
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  clr_start_det                           :1; /*[0], RO, 1'h0, Read this register to clear the START_DET interrupt (bit 10) of the 
                                                          IC_RAW_INTR_STAT register.
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :31; /*[31:1], NA, 31'h0, */
    }b;
}i2c_clr_start_det_t;


//clr_gen_call, offset:0x68
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  clr_gen_call                            :1; /*[0], RO, 1'h0, Read this register to clear the GEN_CALL interrupt (bit 11) of 
                                                          IC_RAW_INTR_STAT register.
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :31; /*[31:1], NA, 31'h0, */
    }b;
}i2c_clr_gen_call_t;


//enable, offset:0x6c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  enable                                  :1; /*[0], RW, 1'h0, Controls whether the DW_apb_i2c is enabled. 
                                                           0: Disables DW_apb_i2c (TX and RX FIFOs are held in an erased state)
                                                           1: Enables DW_apb_i2c
                                                          Software can disable DW_apb_i2c while it is active. However, it is important 
                                                          that care be taken to ensure that DW_apb_i2c is disabled properly. A 
                                                          recommended procedure is described in ?Disabling DW_apb_i2c? on page 62.
                                                          When DW_apb_i2c is disabled, the following occurs:
                                                           The TX FIFO and RX FIFO get flushed.
                                                           Status bits in the IC_INTR_STAT register are still active until DW_apb_i2c 
                                                          goes into IDLE state.
                                                          If the module is transmitting, it stops as well as deletes the contents of the 
                                                          transmit buffer after the current transfer is complete. If the module is receiving, 
                                                          the DW_apb_i2c stops the current transfer at the end of the current byte and 
                                                          does not acknowledge the transfer.
                                                          In systems with asynchronous pclk and ic_clk when IC_CLK_TYPE 
                                                          parameter set to asynchronous (1), there is a two ic_clk delay when enabling 
                                                          or disabling the DW_apb_i2c.
                                                          For a detailed description on how to disable DW_apb_i2c, refer to ?Disabling 
                                                          DW_apb_i2c? on page 62.
                                                          Reset value: 0x0*/
        uint32_t  abort                                   :1; /*[1], RW, 1'h0, When set, the controller initiates the transfer abort.
                                                           0: ABORT not initiated or ABORT done
                                                           1: ABORT operation in progress
                                                          The software can abort the I2C transfer in master mode by setting this bit. The 
                                                          software can set this bit only when ENABLE is already set; otherwise, the 
                                                          controller ignores any write to ABORT bit. The software cannot clear the 
                                                          ABORT bit once set. In response to an ABORT, the controller issues a STOP 
                                                          and flushes the Tx FIFO after completing the current transfer, then sets the 
                                                          TX_ABORT interrupt after the abort operation. The ABORT bit is cleared 
                                                          automatically after the abort operation.
                                                          For a detailed description on how to abort I2C transfers, refer to ?Aborting I2C 
                                                          Transfers? on page 63.
                                                          Reset value: 0x0*/
        uint32_t  tx_cmd_block                            :1; /*[2], RW, 1'h0, In Master mode
                                                          1?b1: Blocks the transmission of data on I2C bus even if Tx FIFO has data 
                                                          to transmit.
                                                          1?b0: The transmission of data starts on I2C bus automatically, as soon as 
                                                          the first data is available in the Tx FIFO.
                                                          Reset value: IC_TX_CMD_BLOCK_DEFAULT 
                                                          Dependencies: This Register bit value is applicable only when 
                                                          IC_TX_CMD_BLOCK =1.
                                                          Note: To block the execution of Master commands, set the TX_CMD_BLOCK 
                                                          bit only when Tx FIFO is empty (IC_STATUS[2]=1) and the master is in the 
                                                          Idle state (IC_STATUS[5] == 0). Any further commands put in the Tx FIFO are 
                                                          not executed until TX_CMD_BLOCK bit is unset.*/
        uint32_t  sda_stuck_recovery_enable               :1; /*[3], RW, 1'h0, If SDA is stuck at low indicated through the TX_ABORT interrupt 
                                                          (IC_TX_ABRT_SOURCE[17]), then this bit is used as a control knob to initiate 
                                                          the SDA Recovery Mechanism (that is, send at most 9 SCL clocks and STOP 
                                                          to release the SDA line) and then this bit gets auto clear.
                                                          This bit is enabled only when IC_BUS_CLEAR_FEATURE = 1.
                                                          Dependencies: This field is not applicable in Ultra-Fast speed mode ( 
                                                          IC_ULTRA_FAST_MODE=1)
                                                          Reset Value: 0x0*/
        uint32_t  reserved1                               :12; /*[15:4], NA, 12'h0, Reserved*/
        uint32_t  smbus_clk_reset                         :1; /*[16], RW, 1'h0, This bit is used in SMBus Host mode to initiate the SMBus Master Clock 
                                                          Reset. This bit should be enabled only when Master is in idle. Whenever this 
                                                          bit is enabled, the SMBCLK is held low for the IC_SCL_STUCK_TIMEOUT 
                                                          ic_clk cycles to reset the SMBus Slave devices.
                                                          Dependencies: This Register bit value is applicable only when
                                                          IC_SMBUS=1
                                                          Reset Value: 0x0*/
        uint32_t  smbus_suspend_en                        :1; /*[17], RW, 1'h0, The SMBUS_SUSPEND_EN register bit is used to control assertion and de_x005fassertion of SMBSUS signal.
                                                          0: De-assert SMBSUS signal
                                                          1: Assert SMBSUS signal
                                                          Dependencies: This Register bit value is applicable only when 
                                                          IC_SMBUS_SUSPEND_ALERT=1
                                                          Reset Value: 0x0*/
        uint32_t  smbus_alert_en                          :1; /*[18], RW, 1'h0, The SMBUS_ALERT_CTRL register bit is used to control assertion of 
                                                          SMBALERT signal.
                                                          1: Assert SMBALERT signal
                                                          This register bit is auto-cleared after detection of Acknowledgement from 
                                                          master for Alert Response address.
                                                          Dependencies: This Register bit value is applicable only when 
                                                          IC_SMBUS_SUSPEND_ALERT=1 
                                                          Reset Value: 0x0*/
        uint32_t  reserved0                               :13; /*[31:19], NA, 13'h0, */
    }b;
}i2c_enable_t;


//status, offset:0x70
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  activity                                :1; /*[0], RO, 1'h0, I2C Activity Status. 
                                                          Reset value: 0x0*/
        uint32_t  tfnf                                    :1; /*[1], RO, 1'h0, Transmit FIFO Not Full. Set when the transmit FIFO contains one or 
                                                          more empty locations, and is cleared when the FIFO is full.
                                                           0: Transmit FIFO is full
                                                           1: Transmit FIFO is not full
                                                          Reset value: 0x1*/
        uint32_t  tfe                                     :1; /*[2], RO, 1'h0, Transmit FIFO Completely Empty. When the transmit FIFO is 
                                                          completely empty, this bit is set. When it contains one or more valid 
                                                          entries, this bit is cleared. This bit field does not request an 
                                                          interrupt.
                                                           0: Transmit FIFO is not empty
                                                           1: Transmit FIFO is empty
                                                          Reset value: 0x1*/
        uint32_t  rfne                                    :1; /*[3], RO, 1'h0, Receive FIFO Not Empty. This bit is set when the receive FIFO 
                                                          contains one or more entries; it is cleared when the receive FIFO is 
                                                          empty. 
                                                          0: Receive FIFO is empty
                                                          1: Receive FIFO is not empty
                                                          Reset value: 0x0*/
        uint32_t  rff                                     :1; /*[4], RO, 1'h0, Receive FIFO Completely Full. When the receive FIFO is 
                                                          completely full, this bit is set. When the receive FIFO contains one 
                                                          or more empty location, this bit is cleared.
                                                          0: Receive FIFO is not full
                                                          1: Receive FIFO is full
                                                          Reset value: 0x0*/
        uint32_t  mst_activity                            :1; /*[5], RO, 1'h0, Master FSM Activity Status. When the Master Finite State Machine 
                                                          (FSM) is not in the IDLE state, this bit is set.
                                                          0: Master FSM is in IDLE state so the Master part of 
                                                          DW_apb_i2c is not Active
                                                          1: Master FSM is not in IDLE state so the Master part of 
                                                          DW_apb_i2c is Active
                                                          NOTE: IC_STATUS[0]?that is, ACTIVITY bit?is the OR of 
                                                          SLV_ACTIVITY and MST_ACTIVITY bits.
                                                          Reset value: 0x0*/
        uint32_t  slv_activity                            :1; /*[6], RO, 1'h0, Slave FSM Activity Status. When the Slave Finite State Machine 
                                                          (FSM) is not in the IDLE state, this bit is set.
                                                           0: Slave FSM is in IDLE state so the Slave part of DW_apb_i2c 
                                                          is not Active
                                                           1: Slave FSM is not in IDLE state so the Slave part of 
                                                          DW_apb_i2c is Active
                                                          Reset value: 0x0*/
        uint32_t  mst_hold_tx_fifo_empty                  :1; /*[7], RO, 1'h0, If the IC_EMPTYFIFO_HOLD_MASTER_EN parameter is set to 1, 
                                                          the DW_apb_i2c master stalls the write transfer when Tx FIFO is 
                                                          empty, and the the last byte does not have the Stop bit set.
                                                          This bit indicates the BUS hold when the master holds the bus 
                                                          because of the Tx FIFO being empty, and the the previous 
                                                          transferred command does not have the Stop bit set. (This kind of 
                                                          Bus hold is applicable if IC_EMPTYFIFO_HOLD_MASTER_EN is 
                                                          set to 1).
                                                          Reset value: 0x0
                                                          Dependencies: This Register bit value is applicable only when
                                                          IC_STAT_FOR_CLK_STRETCH=1*/
        uint32_t  mst_hold_rx_fifo_full                   :1; /*[8], RO, 1'h0, This bit indicates the BUS Hold in Master mode due to Rx FIFO is 
                                                          Full and additional byte has been received (This kind of Bus hold is 
                                                          applicable if IC_RX_FULL_HLD_BUS_EN is set to 1).
                                                          Reset value: 0x0
                                                          Dependencies: This Register bit value is applicable only when
                                                          IC_STAT_FOR_CLK_STRETCH=1*/
        uint32_t  slv_hold_tx_fifo_empty                  :1; /*[9], RO, 1'h0, This bit indicates the BUS Hold in Slave mode for the Read request 
                                                          when the Tx FIFO is empty. The Bus is in hold until the Tx FIFO has 
                                                          data to Transmit for the read request.
                                                          Reset value: 0x0
                                                          Dependencies: This Register bit value is applicable only when 
                                                          IC_STAT_FOR_CLK_STRETCH=1.*/
        uint32_t  slv_hold_rx_fifo_full                   :1; /*[10], RO, 1'h0, This bit indicates the BUS Hold in Slave mode due to the Rx FIFO 
                                                          being Full and an additional byte being received (this kind of Bus 
                                                          hold is applicable if IC_RX_FULL_HLD_BUS_EN is set to 1).
                                                          Reset value: 0x0
                                                          Dependencies: This Register bit value is applicable only when 
                                                          IC_STAT_FOR_CLK_STRETCH=1.*/
        uint32_t  sda_stuck_not_recovered                 :1; /*[11], RO, 1'h0, This bit indicates the BUS Hold in Slave mode due to the Rx FIFO 
                                                          being Full and an additional byte being received (this kind of Bus 
                                                          hold is applicable if IC_RX_FULL_HLD_BUS_EN is set to 1).
                                                          Reset value: 0x0
                                                          Dependencies: This Register bit value is applicable only when 
                                                          IC_STAT_FOR_CLK_STRETCH=1.*/
        uint32_t  reserved1                               :4; /*[15:12], NA, 4'h0, Reserved*/
        uint32_t  smbus_quick_cmd_bit                     :1; /*[16], RO, 1'h0, This bit indicates the R/W bit of the Quick command received. This 
                                                          bit will be cleared after the user has read this bit.
                                                          Dependencies: Enabled only when IC_SMBUS=1 is set to 1.
                                                          Reset Value: 0x0*/
        uint32_t  smbus_slave_addr_valid                  :1; /*[17], RO, 1'h0, This bit indicates whether the SMBus Slave address (ic_sar[6:0]) is 
                                                          valid or not.
                                                          Dependencies: Enabled only when IC_SMBUS_ARP=1 is set to 1.
                                                          Reset Value: 0x0*/
        uint32_t  smbus_slave_addr_resolved               :1; /*[18], RO, 1'h0, This bit indicates whether the SMBus Slave address (ic_sar[6:0]) is 
                                                          Resolved by ARP Master.
                                                          Dependencies: Enabled only when IC_SMBUS_ARP=1 is set to 1.
                                                          Reset Value: 0x0*/
        uint32_t  smbus_suspend_status                    :1; /*[19], RO, 1'b0, This bit indicates whether the status of the input signal is 
                                                          ic_smbus_sus_in_n. This signal is asserted when the SMBus 
                                                          Suspend signal is asserted by the SMBus Host.
                                                          Dependencies: Enabled only when 
                                                          IC_SMBUS_SUSPEND_ALERT=1 is set to 1.
                                                          Reset Value: 0x0*/
        uint32_t  smbus_alert_status                      :1; /*[20], RO, 1'h0, This bit indicates whether the status of the input signal is 
                                                          ic_smbus_alert_in_n. This signal is asserted when the SMBus Alert 
                                                          signal is asserted by the SMBus Device.
                                                          Dependencies: Enabled only when 
                                                          IC_SMBUS_SUSPEND_ALERT=1 is set to 1.
                                                          Reset Value: 0x0*/
        uint32_t  reserved0                               :11; /*[31:21], NA, 11'h0, */
    }b;
}i2c_status_t;


//tx_fifo_lvl, offset:0x74
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  clr_rx_done                             :4; /*[3:0], RO, 4'h0, Read this register to clear the RX_DONE interrupt (bit 7) of the 
                                                          IC_RAW_INTR_STAT register.
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :28; /*[31:4], NA, 28'h0, */
    }b;
}i2c_tx_fifo_lvl_t;


//rx_fifo_lvl, offset:0x78
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  clr_rx_done                             :4; /*[3:0], RO, 4'h0, Read this register to clear the RX_DONE interrupt (bit 7) of the 
                                                          IC_RAW_INTR_STAT register.
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :28; /*[31:4], NA, 28'h0, */
    }b;
}i2c_rx_fifo_lvl_t;


//sda_hold, offset:0x7c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ic_sda_tx_hold                          :16; /*[15:0], RW, 16'h0, Sets the required SDA hold time in units of ic_clk period, when 
                                                          DW_apb_i2c acts as a transmitter.
                                                          Reset value: IC_DEFAULT_SDA_HOLD*/
        uint32_t  ic_sda_rx_hold                          :8; /*[23:16], RW, 8'h0, Sets the required SDA hold time in units of ic_clk period, when 
                                                          DW_apb_i2c acts as a reciever.
                                                          Reset value: IC_DEFAULT_SDA_HOLD*/
        uint32_t  reserved0                               :8; /*[31:24], NA, 8'h0, */
    }b;
}i2c_sda_hold_t;


//tx_abrt_source, offset:0x80
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  abrt_7b_addr_noack                      :1; /*[0], RO, 1'h0, 1: Master is in 7-bit addressing mode and 
                                                          the address sent was not acknowledged by 
                                                          any slave.
                                                          Dependency: This field is not applicable in 
                                                          Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          Reset value: 0x0*/
        uint32_t  abrt_10addr1_noack                      :1; /*[1], RO, 1'h0, 1: Master is in 10-bit address mode and the 
                                                          first 10-bit address byte was not 
                                                          acknowledged by any slave.
                                                          Dependency: This field is not applicable in 
                                                          Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          Reset value: 0x0*/
        uint32_t  abrt_10addr2_noack                      :1; /*[2], RO, 1'h0, 1: Master is in 10-bit address mode and the 
                                                          second address byte of the 10-bit address 
                                                          was not acknowledged by any slave.
                                                          Dependency: This field is not applicable in 
                                                          Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          Reset value: 0x0*/
        uint32_t  abrt_txdata_noack                       :1; /*[3], RO, 1'h0, 1: This is a master-mode only bit. Master 
                                                          has received an acknowledgement for the 
                                                          address, but when it sent data byte(s) 
                                                          following the address, it did not receive an 
                                                          acknowledge from the remote slave(s).
                                                          Dependency: This field is not applicable in 
                                                          Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          Reset value: 0x0*/
        uint32_t  abrt_gcall_noack                        :1; /*[4], RO, 1'h0, 1: DW_apb_i2c in master mode sent a 
                                                          General Call and no slave on the bus 
                                                          acknowledged the General Call.
                                                          Dependency: This field is not applicable in 
                                                          Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          Reset value: 0x0*/
        uint32_t  abrt_gcall_read                         :1; /*[5], RO, 1'h0, 1: DW_apb_i2c in master mode sent a 
                                                          General Call but the user programmed the 
                                                          byte following the General Call to be a read 
                                                          from the bus (IC_DATA_CMD[9] is set to 1).
                                                          Dependency: This field is not applicable in 
                                                          Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          Reset value: 0x0*/
        uint32_t  abrt_hs_ackdet                          :1; /*[6], RO, 1'h0, 1: Master is in High Speed mode and the 
                                                          High Speed Master code was 
                                                          acknowledged (wrong behavior).
                                                          Dependency: This field is not applicable in 
                                                          Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          Reset value: 0x0*/
        uint32_t  abrt_sbyte_ackdet                       :1; /*[7], RO, 1'h0, 1: Master has sent a START Byte and the 
                                                          START Byte was acknowledged (wrong 
                                                          behavior).
                                                          Dependency: This field is not applicable in 
                                                          Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          Reset value: 0x0*/
        uint32_t  abrt_hs_norstrt                         :1; /*[8], RO, 1'h0, 1: The restart is disabled 
                                                          (IC_RESTART_EN bit (IC_CON[5]) = 0) 
                                                          and the user is trying to use the master to 
                                                          transfer data in High Speed mode.
                                                          Dependency: This field is not applicable in 
                                                          Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          Reset value: 0x0*/
        uint32_t  abrt_sbyte_norstrt                      :1; /*[9], RO, 1'h0, To clear Bit 9, the source of the 
                                                          ABRT_SBYTE_NORSTRT must be fixed first; 
                                                          restart must be enabled (IC_CON[5]=1), the 
                                                          SPECIAL bit must be cleared (IC_TAR[11]), or 
                                                          the GC_OR_START bit must be cleared 
                                                          (IC_TAR[10]). Once the source of the 
                                                          ABRT_SBYTE_NORSTRT is fixed, then this 
                                                          bit can be cleared in the same manner as 
                                                          other bits in this register. If the source of the 
                                                          ABRT_SBYTE_NORSTRT is not fixed before 
                                                          attempting to clear this bit, bit 9 clears for one 
                                                          cycle and then gets re-asserted.
                                                          1: The restart is disabled (IC_RESTART_EN
                                                          bit (IC_CON[5]) = 0) and the user is trying to 
                                                          send a START Byte.
                                                          Reset value: 0x0*/
        uint32_t  abrt_10b_rd_norstrt                     :1; /*[10], RO, 1'h0, 1: The restart is disabled 
                                                          (IC_RESTART_EN bit (IC_CON[5]) = 0) 
                                                          and the master sends a read command in 
                                                          10-bit addressing mode.
                                                          Dependencies: This field is not applicable in 
                                                          Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1).
                                                          Reset value: 0x0*/
        uint32_t  abrt_master_dis                         :1; /*[11], RO, 1'h0, 1: User tries to initiate a Master operation 
                                                          with the Master mode disabled.
                                                          Reset value: 0x0*/
        uint32_t  arb_lost                                :1; /*[12], RO, 1'h0, 1: Master has lost arbitration, or if 
                                                          IC_TX_ABRT_SOURCE[14] is also set, 
                                                          then the slave transmitter has lost 
                                                          arbitration.
                                                          Dependency: This field is not applicable in 
                                                          Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          Reset value: 0x0*/
        uint32_t  abrt_slvflush_txfifo                    :1; /*[13], RO, 1'h0, 1: Slave has received a read command and 
                                                          some data exists in the TX FIFO so the 
                                                          slave issues a TX_ABRT interrupt to flush 
                                                          old data in TX FIFO.
                                                          Dependency: This field is not applicable in 
                                                          Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          Reset value: 0x0*/
        uint32_t  abrt_slv_arblost                        :1; /*[14], RO, 1'h0, 1: Slave lost the bus while transmitting data 
                                                          to a remote master. 
                                                          IC_TX_ABRT_SOURCE[12] is set at the 
                                                          same time. 
                                                          Dependency: This field is not applicable in 
                                                          Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          NOTE: Even though the slave never ?owns? the 
                                                          bus, something could go wrong on the bus. 
                                                          This is a fail safe check. For instance, during a 
                                                          data transmission at the low-to-high transition 
                                                          of SCL, if what is on the data bus is not what is 
                                                          supposed to be transmitted, then DW_apb_i2c 
                                                          no longer own the bus.
                                                          Dependency: 
                                                          Reset value: 0x0*/
        uint32_t  abrt_slvrd_intx                         :1; /*[15], RO, 1'h0, 1: When the processor side responds to a 
                                                          slave mode request for data to be transmitted 
                                                          to a remote master and user writes a 1 in CMD
                                                          (bit 8) of IC_DATA_CMD register.
                                                          Dependency: This field is not applicable in 
                                                          Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          Reset value: 0x0*/
        uint32_t  abrt_user_abrt                          :1; /*[16], RO, 1'h0, This is a master-mode-only bit. Master has 
                                                          detected the transfer abort (IC_ENABLE[1]).
                                                          Reset value: 0x0*/
        uint32_t  abrt_sda_stuck_at_low                   :1; /*[17], RO, 1'h0, This is a master-mode-only bit. Master detects 
                                                          the SDA is Stuck at low for the 
                                                          IC_SDA_STUCK_AT_LOW_TIMEOUT value 
                                                          of ic_clks.
                                                          Dependency: This field is not applicable in 
                                                          Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          Reset value: 0x0*/
        uint32_t  abrt_device_noack                       :1; /*[18], RO, 1'h0, This is a master-mode-only bit. Master initiates 
                                                          the DEVICE_ID transfer and the device ID sent 
                                                          is not acknowledged by any slave.
                                                          Dependency: This field is not applicable in 
                                                          Ultra-Fast speed mode 
                                                          (IC_ULTRA_FAST_MODE=1)
                                                          Reset value: 0x0*/
        uint32_t  abrt_device_slvaddr_noack               :1; /*[19], RO, 1'h0, This is a master-mode-only bit. Master is 
                                                          initiating the DEVICE_ID transfer and the slave 
                                                          address sent was not acknowledged by any 
                                                          slave.
                                                          Reset value: 0x0*/
        uint32_t  abrt_device_write                       :1; /*[20], RO, 1'h0, This is a master-mode-only bit. Master is 
                                                          initiating the DEVICE_ID transfer and the Tx_x0002_FIFO consists of write commands.
                                                          Reset Value: 0x0*/
        uint32_t  reserved0                               :2; /*[22:21], RO, 2'h0, */
        uint32_t  tx_flush_cnt                            :9; /*[31:23], RO, 9'h0, This field indicates the number of Tx FIFO data 
                                                          commands that are flushed due to TX_ABRT 
                                                          interrupt. It is cleared whenever I2C is 
                                                          disabled.
                                                          Reset value: 0x0*/
    }b;
}i2c_tx_abrt_source_t;


//gen_slv_nack, offset:0x84
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  nack                                    :1; /*[0], RW, 1'h0, Generate NACK. This NACK generation only occurs when DW_apb_i2c is a slave_x005freceiver. If this register is set to a value of 1, it can only generate a NACK after a 
                                                          data byte is received; hence, the data transfer is aborted and the data received is 
                                                          not pushed to the receive buffer. 
                                                          When the register is set to a value of 0, it generates NACK/ACK, depending on 
                                                          normal criteria. 
                                                          1 = generate NACK after data byte received
                                                          0 = generate NACK/ACK normally
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :31; /*[31:1], NA, 31'h0, */
    }b;
}i2c_gen_slv_nack_t;


//dma_ctrl, offset:0x88
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  rdmae                                   :1; /*[0], RW, 1'h0, Receive DMA Enable. This bit enables/disables the receive FIFO DMA channel.
                                                           0 = Receive DMA disabled
                                                           1 = Receive DMA enabled 
                                                          Reset value: 0x0*/
        uint32_t  tdmae                                   :1; /*[1], RW, 1'h0, Transmit DMA Enable. This bit enables/disables the transmit FIFO DMA channel.
                                                           0 = Transmit DMA disabled
                                                           1 = Transmit DMA enabled
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :30; /*[31:2], NA, 30'h0, */
    }b;
}i2c_dma_ctrl_t;


//dma_tx_dl, offset:0x8c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  dmatdl                                  :3; /*[2:0], RW, 3'h0, Transmit Data Level. This bit field controls the level at which a DMA 
                                                          request is made by the transmit logic. It is equal to the watermark level; 
                                                          that is, the dma_tx_req signal is generated when the number of valid 
                                                          data entries in the transmit FIFO is equal to or below this field value, 
                                                          and TDMAE = 1.
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :29; /*[31:3], NA, 29'h0, */
    }b;
}i2c_dma_tx_dl_t;


//dma_rx_dl, offset:0x90
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  dmardl                                  :3; /*[2:0], RW, 3'h0, Receive Data Level. This bit field controls the level at which a DMA request 
                                                          is made by the receive logic. The watermark level = DMARDL+1; that is, 
                                                          dma_rx_req is generated when the number of valid data entries in the 
                                                          receive FIFO is equal to or more than this field value + 1, and RDMAE = 1. 
                                                          For instance, when DMARDL is 0, then dma_rx_req is asserted when 1 or 
                                                          more data entries are present in the receive FIFO. 
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :29; /*[31:3], NA, 29'h0, */
    }b;
}i2c_dma_rx_dl_t;


//sda_setup, offset:0x94
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  sda_setup                               :8; /*[7:0], RW, 8'h0, SDA Setup. It is recommended that if the required delay is 1000ns, then for an 
                                                          ic_clk frequency of 10 MHz, IC_SDA_SETUP should be programmed to a 
                                                          value of 11. IC_SDA_SETUP must be programmed with a minimum value of 2.
                                                          Default Reset value: 0x64, but can be hardcoded by setting the 
                                                          IC_DEFAULT_SDA_SETUP configuration parameter.*/
        uint32_t  reserved0                               :24; /*[31:8], NA, 24'h0, */
    }b;
}i2c_sda_setup_t;


//ack_gen_call, offset:0x98
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ack_gen_call                            :1; /*[0], RW, 1'h0, ACK General Call. When set to 1, DW_apb_i2c responds with a ACK (by 
                                                          asserting ic_data_oe) when it receives a General Call. When set to 0, the 
                                                          DW_apb_i2c does not generate General Call interrupts.
                                                          Default Reset value: 0x1, but can be hardcoded by setting the 
                                                          IC_DEFAULT_ACK_GENERAL_CALL configuration parameter.*/
        uint32_t  reserved0                               :31; /*[31:1], NA, 31'h0, */
    }b;
}i2c_ack_gen_call_t;


//enable_status, offset:0x9c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ic_en                                   :1; /*[0], RO, 1'h0, ic_en Status. This bit always reflects the value driven on the output 
                                                          port ic_en.
                                                           When read as 1, DW_apb_i2c is deemed to be in an enabled 
                                                          state.
                                                           When read as 0, DW_apb_i2c is deemed completely inactive.
                                                          NOTE: The CPU can safely read this bit anytime. When this bit is 
                                                          read as 0, the CPU can safely read SLV_RX_DATA_LOST (bit 2) 
                                                          and SLV_DISABLED_WHILE_BUSY (bit 1).
                                                          Reset value: 0x0*/
        uint32_t  slv_disabled_while_busy                 :1; /*[1], RO, 1'h0, Slave Disabled While Busy (Transmit, Receive). This bit indicates if 
                                                          a potential or active Slave operation has been aborted due to 
                                                          setting bit 0 of the IC_ENABLE register from 1 to 0. This bit is set 
                                                          when the CPU writes a 0 to bit 0 of IC_ENABLE while: (a) 
                                                          DW_apb_i2c is receiving the address byte of the Slave-Transmitter 
                                                          operation from a remote master; OR, (b) address and data bytes of 
                                                          the Slave-Receiver operation from a remote master.
                                                          When read as 1, DW_apb_i2c is deemed to have forced a NACK 
                                                          during any part of an I2C transfer, irrespective of whether the I2C 
                                                          address matches the slave address set in DW_apb_i2c (IC_SAR
                                                          register) OR if the transfer is completed before bit 0 of IC_ENABLE 
                                                          is set to 0, but has not taken effect. 
                                                          NOTE: If the remote I2C master terminates the transfer with a 
                                                          STOP condition before the DW_apb_i2c has a chance to NACK a 
                                                          transfer, and bit 0 of IC_ENABLE has been set to 0, then this bit 
                                                          will also be set to 1.
                                                          When read as 0, DW_apb_i2c is deemed to have been disabled 
                                                          when there is master activity, or when the I2C bus is idle.
                                                          NOTE: The CPU can safely read this bit when IC_EN (bit 0) is read 
                                                          as 0.
                                                          Reset value: 0x0*/
        uint32_t  slv_rx_data_lost                        :1; /*[2], RO, 1'h0, Slave Received Data Lost. This bit indicates if a Slave-Receiver 
                                                          operation has been aborted with at least one data byte received 
                                                          from an I2C transfer due to setting IC_ENABLE[0] from 1 to 0.
                                                          When read as 1, DW_apb_i2c is deemed to have been actively 
                                                          engaged in an aborted I2C transfer (with matching address) and 
                                                          the data phase of the I2C transfer has been entered, even though a 
                                                          data byte has been responded with a NACK. 
                                                          NOTE: If the remote I2C master terminates the transfer with a 
                                                          STOP condition before the DW_apb_i2c has a chance to NACK a 
                                                          transfer, and IC_ENABLE[0] has been set to 0, then this bit is also 
                                                          set to 1.
                                                          When read as 0, DW_apb_i2c is deemed to have been disabled 
                                                          without being actively involved in the data phase of a Slave_x005fReceiver transfer.
                                                          NOTE: The CPU can safely read this bit when IC_EN (bit 0) is read 
                                                          as 0.
                                                          Reset value: 0x0*/
        uint32_t  reserved0                               :29; /*[31:3], NA, 29'h0, */
    }b;
}i2c_enable_status_t;


//fs_spklen, offset:0xa0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ic_fs_spklen                            :8; /*[7:0], RW, 8'h0, This register must be set before any I2C bus transaction can take place to 
                                                          ensure stable operation. This register sets the duration, measured in ic_clk
                                                          cycles, of the longest spike in the SCL or SDA lines that are filtered out by 
                                                          the spike suppression logic; for more information, refer to ?Spike 
                                                          Suppression? on page 64.
                                                          This register can be written only when the I2C interface is disabled, which 
                                                          corresponds to IC_ENABLE[0] being set to 0. Writes at other times have 
                                                          no effect.
                                                          The minimum valid value is 1; hardware prevents values less than this 
                                                          being written, and if attempted, results in 1 being set. 
                                                          Reset value: IC_DEFAULT_FS_SPKLEN configuration parameter*/
        uint32_t  reserved0                               :24; /*[31:8], NA, 24'h0, */
    }b;
}i2c_fs_spklen_t;


//comp_param_1, offset:0xf4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  apb_data_width                          :2; /*[1:0], RO, 2'h0, The value of this register is derived from the 
                                                          APB_DATA_WIDTH coreConsultant parameter. For a 
                                                          description of this parameter, see Table 4-1 on page 105.  0x0 = 8 bits
                                                           0x1 = 16 bits
                                                           0x2 = 32 bits
                                                           0x3 = Reserved*/
        uint32_t  max_speed_mode                          :2; /*[3:2], RO, 2'h0, The value of this register is derived from the 
                                                          IC_MAX_SPEED_MODE coreConsultant parameter. For a 
                                                          description of this parameter, see Table 4-1 on page 105.  0x0 = Reserved
                                                           0x1 = Standard
                                                           0x2 = Fast
                                                           0x3 = High
                                                          Dependency: This field is not applicable in Ultra-Fast speed 
                                                          mode ( IC_ULTRA_FAST_MODE=1)*/
        uint32_t  hc_count_values                         :1; /*[4], RO, 1'h0, The value of this register is derived from the 
                                                          IC_HC_COUNT_VALUES coreConsultant parameter. For a 
                                                          description of this parameter, see Table 4-1 on page 105.  0: False
                                                           1: True*/
        uint32_t  intr_io                                 :1; /*[5], RO, 1'h0, The value of this register is derived from the IC_INTR_IO 
                                                          coreConsultant parameter. For a description of this 
                                                          parameter, see Table 4-1 on page 105.  0: Individual
                                                           1: Combined*/
        uint32_t  ic_con                                  :1; /*[6], RO, 1'h0, The value of this register is derived from the IC_HAS_DMA 
                                                          coreConsultant parameter. For a description of this 
                                                          parameter, see Table 4-1 on page 105.  0: False
                                                           1: True*/
        uint32_t  add_encoded_params                      :1; /*[7], RO, 1'h0, The value of this register is derived from the 
                                                          IC_ADD_ENCODED_PARAMS coreConsultant parameter. 
                                                          For a description of this parameter, see Table 4-1 on page 
                                                          105. Reading 1 in this bit means that the capability of reading 
                                                          these encoded parameters via software has been included. 
                                                          Otherwise, the entire register is 0 regardless of the setting of 
                                                          any other parameters that are encoded in the bits.
                                                           0: False
                                                           1: True*/
        uint32_t  rx_buffer_depth                         :8; /*[15:8], RO, 8'h0, The value of this register is derived from the 
                                                          IC_TX_BUFFER_DEPTH coreConsultant parameter. 
                                                           0x00 = Reserved
                                                           0x01 = 2
                                                           0x02 = 3
                                                          ? 0xFF = 256*/
        uint32_t  tx_buffer_depth                         :8; /*[23:16], RO, 8'h0, The value of this register is derived from the 
                                                          IC_TX_BUFFER_DEPTH coreConsultant parameter. 
                                                           0x00 = Reserved
                                                           0x01 = 2
                                                           0x02 = 3
                                                          ? 0xFF = 256*/
        uint32_t  reserved0                               :8; /*[31:24], NA, 8'h0, */
    }b;
}i2c_comp_param_1_t;


//comp_version, offset:0xf8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ic_comp_version                         :32; /*[31:0], RO, 32'h0, Specific values for this register are described in the Releases Table 
                                                          in the AMBA 2 release notes*/
    }b;
}i2c_comp_version_t;


//comp_type, offset:0xfc
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ic_comp_type                            :32; /*[31:0], RO, 32'h44570140, Designware Component Type number = 0x44_57_01_40. This 
                                                          assigned unique hex value is constant and is derived from the two 
                                                          ASCII letters ?DW? followed by a 16-bit unsigned number.*/
    }b;
}i2c_comp_type_t;

typedef struct
{
    volatile    i2c_ctrl_t                              ctrl;
    volatile    i2c_tgt_addr_t                          tgt_addr;
    volatile    i2c_slave_addr_t                        slave_addr;
    volatile    reg_rsvd_space_t                        reserved0;
    volatile    i2c_data_cmd_t                          data_cmd;
    volatile    i2c_scl_clk_hi_t                        scl_clk_hi;
    volatile    i2c_scl_clk_low_t                       scl_clk_low;
    volatile    i2c_fast_scl_clk_hi_t                   fast_scl_clk_hi;
    volatile    i2c_fast_scl_clk_low_t                  fast_scl_clk_low;
    volatile    reg_rsvd_space_t                        reserved1[2];
    volatile    i2c_int_status_t                        int_status;
    volatile    i2c_int_msk_t                           int_msk;
    volatile    i2c_raw_int_status_t                    raw_int_status;
    volatile    i2c_rx_fifo_thres_t                     rx_fifo_thres;
    volatile    i2c_tx_fifo_thres_t                     tx_fifo_thres;
    volatile    i2c_clr_ci_int_t                        clr_ci_int;
    volatile    i2c_clr_rx_under_t                      clr_rx_under;
    volatile    i2c_clr_rx_over_t                       clr_rx_over;
    volatile    i2c_clr_tx_over_t                       clr_tx_over;
    volatile    i2c_clr_rd_req_t                        clr_rd_req;
    volatile    i2c_clr_tx_abrt_t                       clr_tx_abrt;
    volatile    i2c_clr_rx_done_t                       clr_rx_done;
    volatile    i2c_clr_activity_t                      clr_activity;
    volatile    i2c_clr_stop_det_t                      clr_stop_det;
    volatile    i2c_clr_start_det_t                     clr_start_det;
    volatile    i2c_clr_gen_call_t                      clr_gen_call;
    volatile    i2c_enable_t                            enable;
    volatile    i2c_status_t                            status;
    volatile    i2c_tx_fifo_lvl_t                       tx_fifo_lvl;
    volatile    i2c_rx_fifo_lvl_t                       rx_fifo_lvl;
    volatile    i2c_sda_hold_t                          sda_hold;
    volatile    i2c_tx_abrt_source_t                    tx_abrt_source;
    volatile    i2c_gen_slv_nack_t                      gen_slv_nack;
    volatile    i2c_dma_ctrl_t                          dma_ctrl;
    volatile    i2c_dma_tx_dl_t                         dma_tx_dl;
    volatile    i2c_dma_rx_dl_t                         dma_rx_dl;
    volatile    i2c_sda_setup_t                         sda_setup;
    volatile    i2c_ack_gen_call_t                      ack_gen_call;
    volatile    i2c_enable_status_t                     enable_status;
    volatile    i2c_fs_spklen_t                         fs_spklen;
    volatile    reg_rsvd_space_t                        reserved2[20];
    volatile    i2c_comp_param_1_t                      comp_param_1;
    volatile    i2c_comp_version_t                      comp_version;
    volatile    i2c_comp_type_t                         comp_type;
}hwp_i2c_t;

#endif
