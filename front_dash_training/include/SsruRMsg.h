/**
 * @file SsruRMsg.h
 * @author ChiHo (nganchihon@gmail.com),
 *         Planeson (carson.cpk@proton.me)
 * @brief Rear SSRU CAN message structures.
 * @version 1.0.1
 * @date 2026-12-29
 *
 * @copyright Copyright (c) 2026 Red Bird Racing
 */
#ifndef SSRU_R_MSG_H
#define SSRU_R_MSG_H

#include <stdint.h>

typedef struct{
    uint16_t pot_fl_in;
    uint16_t pot_fr_in;
    uint8_t imu1_a_x;
    uint8_t imu1_a_y;
    uint8_t imu1_a_z;
    uint8_t imu1_g_x;

} SsruR750;

typedef struct{
    uint8_t imu1_g_y;
    uint8_t imu1_g_z;
    uint8_t pump_status;
    uint8_t pump_mode;

} SsruR751;

typedef struct{
    uint16_t braketemp1_in;
    uint16_t braketemp2_in;
    uint16_t padding;
    uint16_t pump_ntc_50k_in;
} SsruR752;

typedef struct{
    uint16_t flow_in;
} SsruR753;

#endif