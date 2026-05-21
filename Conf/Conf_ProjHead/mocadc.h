/*
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *  E D C / M E D - interface header of atomic component SWAdp
 *
 *  Hint:
 *  -----
 *  This header must not be included recursively!!!
 *  The header contains includes only and represents the import interface of the atomic component.
 *  In future the header will be generated out of the msr-file.
 *
 ***************************************************************************************************
 */

#ifndef _MOCADC_H
#define _MOCADC_H

extern uint8 MoCADC_stMsg;

/* Bits in MoCADC_st */
#define MOCADC_NTPACTV_MSK 0x01U /* Bit0: no-load test pulse activated          */
#define MOCADC_NTPREL_MSK  0x02U /* Bit1:no-load test pulse released            */
#define MOCADC_TSTERR_MSK  0x04U /* Bit2:test voltage permanently out of range  */
#define MOCADC_CMPERR_MSK  0x10U /* Bit4:test voltage permanently out of range  */
#define MOCADC_RATERR_MSK  0x20U /* Bit5:voltage ratio permanently out of range */
#define MOCADC_NTPERR_MSK  0x40U /* Bit6:permanent error in no-load test pulse  */
#define MOCADC_DEF_MSK     0x80U /* Bit7:any permanent error in mocadc occured  */

/* Compatibility to earlier versions... */
#define MOCADC_NTP_REL_MSK  MOCADC_NTPREL_MSK
#define MOCADC_NTP_ACTV_MSK MOCADC_NTPACTV_MSK

#endif 