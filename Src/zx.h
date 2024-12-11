#ifndef ZX_H
#define ZX_H

#include <stdbool.h>
#include <stdint.h>
/* Acceptable ZX Sensor version */
#define ZX_MODEL_VER        0x01

/* Acceptable ZX Sensor register map */
#define ZX_REG_MAP_VER      0x01

/* ZX Sensor register addresses */
#define ZX_STATUS           0x00
#define ZX_DRE              0x01
#define ZX_DRCFG            0x02
#define ZX_GESTURE          0x04
#define ZX_GSPEED           0x05
#define ZX_DCM              0x06
#define ZX_XPOS             0x08
#define ZX_ZPOS             0x0A
#define ZX_LRNG             0x0C
#define ZX_RRNG             0x0E
#define ZX_REGVER           0xFE
#define ZX_MODEL            0xFF

#define RIGHT_SWIPE 0x01
#define LEFT_SWIPE 0x02
#define HOVER 0x05
/* ZX Sensor bit names */
#define DRE_RNG             0
#define DRE_CRD             1
#define DRE_SWP             2
#define DRE_HOVER           3
#define DRE_HVG             4
#define DRE_EDGE            5
#define DRCFG_POLARITY      0
#define DRCFG_EDGE          1
#define DRCFG_FORCE         6
#define DRCFG_EN            7


#define ZX_ADDR 0x20

/**
 * @brief      Reads data from a specified register of the ZX sensor.
 *
 * @param[in]  addr  The register address to read from.
 *
 * @return     The data read from the register.
 */
int zx_read(uint8_t addr);

/**
 * @brief      Tests the ZX sensor by reading and printing its Model.
 */
void test_zx(void);

/**
 * @brief      Checks if gesture data is available from the ZX sensor.
 *
 * @return     True if gesture data is available, false otherwise.
 */
bool gestureAvailable(void);

/**
 * @brief      Reads the detected gesture from the ZX sensor.
 *
 * @return     The gesture code representing the detected gesture.
 */
uint8_t readGesture(void);


#endif


