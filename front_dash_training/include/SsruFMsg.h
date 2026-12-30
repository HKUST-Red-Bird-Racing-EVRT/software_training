/**
 * @file SsruFMsg.h
 * @author ChiHo (nganchihon@gmail.com),
 *         Planeson (carson.cpk@proton.me)
 * @brief Front SSRU CAN message structures.
 * @version 1.0.1
 * @date 2026-12-29
 *
 * @copyright Copyright (c) 2026 Red Bird Racing
 */
#ifndef SSRU_F_MSG_H
#define SSRU_F_MSG_H

#include <stdint.h>

typedef struct{
    uint16_t pot_fl_in;
    uint16_t pot_fr_in;
    uint8_t imu1_a_x;
    uint8_t imu1_a_y;
    uint8_t imu1_a_z;
    uint8_t imu1_g_x;

} SsruF700;

typedef struct{
    uint8_t imu1_g_y;
    uint8_t imu1_g_z;
    uint8_t imu2_a_x;
    uint8_t imu2_a_y;
    uint8_t imu2_a_z;
    uint8_t imu2_g_x;
    uint8_t imu2_g_y;
    uint8_t imu2_g_z;

} SsruF701;

typedef struct{
    uint16_t encoder;
} SsruF702;

typedef struct{
    uint16_t braketemp1_in;
    uint16_t braketemp2_in;
    uint16_t whatever_temp;
} SsruF703;

#endif