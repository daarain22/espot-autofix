/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/

#ifndef RBA_DISTAB_TYPES_H
#define RBA_DISTAB_TYPES_H

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/
typedef unsigned long long rba_Distab_uint64;

/* structures for ETK measurement */
typedef struct
{
    uint8  stActive_u8;
    uint8  Dummy1_u8;
    uint8  Dummy2_u8;
    uint8  Dummy3_u8;
    uint8  numElement64_u8;    /* not available for triggered direct measurement rasters */
    uint8  numElement32_u8;    /* " */
    uint8  numElement16_u8;    /* " */
    uint8  numElement8_u8;     /* " */
    uint32 adMeasure_au32[1];  /* " */
} rba_Distab_V13_tst;

/* structure for ETK Bypass read */
typedef union
{
    uint8  ctPage_u8;
    uint8  ReadBuffer_au8[1];     /* ETK-Bypass calulates Page offset itself */
} rba_Distab_BypRead_tun;

typedef struct
{
    const rba_Distab_BypRead_tun* BypRead_pcun;    /* start address of byp stimuli channel data */
    uint16 numBytesPage_u16;                      /* size of one data page in byte */
}rba_Distab_BypReadInfo_tst;

typedef struct
{
    uint8   Change_u8;
    uint8   Config_u8;
    uint16  Trigger_u16;
    uint32  adOutputTable_u32;
    uint16  numElement64_u16;
    uint16  numElement32_u16;
    uint16  numElement16_u16;
    uint16  numElement8_u16;
    uint32  adMeasure_au32[1];
}rba_Distab_EvtCfgV17_tst;

typedef struct
{
    uint32  EcuStatus_u32;
    uint32  TriggerFlag_u32;
}rba_Distab_EvtOutputV17_tst;

typedef struct
{
    uint8   DistabVersion_u8;
    uint8   Change_u8;
    uint8   First_u8;
    uint8   Number_u8;
}rba_Distab_EvtListInfoV17_tst;

typedef enum
{
    RBA_DISTAB_E_DIRECT = 0,
    RBA_DISTAB_E_INDIRECT,
    RBA_DISTAB_E_TDM
}rba_Distab_TriggerType_ten;

/* RBA_DISTAB_TYPES_H */
#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
