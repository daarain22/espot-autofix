/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 *************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_IoExtCj135
 *  @{
 */

#ifndef RBA_IOEXTCJ135_PBCFG_H
#define RBA_IOEXTCJ135_PBCFG_H

/**
 **********************************************************************************************************************
 * Defines
 **********************************************************************************************************************
 */

#define RBA_IOEXTCJ135_NUM_PB                   2
#define RBA_IOEXTCJ135_4CYL_NUM_DEV             1
#define RBA_IOEXTCJ135_MAX_NUM_DEV              1


#define RBA_IOEXTCJ135_NUM_DIA_CALL_BACK        1

/*
 **********************************************************************************************************************
 * Typedefs
 **********************************************************************************************************************
 */

/* Typedef for Config type index */
typedef uint32 rba_IoExtCj135_ConfigType;

/* Typedef for identifying CDRV signals */
typedef uint16 rba_IoExtCj135_cdrv_idSignal_u16;

/* Typedef for power stage _CdrvGetDiagInfo Post Build table */
typedef struct
{
    const rba_IoExtCj135_cdrv_idSignal_u16  idSignal_u16;
    Std_ReturnType (* const CdrvGetDiagInfo_cfp)(rba_IoExtCj135_cdrv_idSignal_u16,uint32*);
} rba_IoExtCj135_CdrvGetDiagInfo_tst;

/* Typedef for CDRV call back functions (used for discrete power stage diagnosis only) */
typedef struct
{
    void (*const  cdrvCallBack_cfp)(void);
}rba_IoExtCj135_DiagCallback_tst;

/* Typedef for test pulse description data */
typedef struct
{
    const uint16 tiTstPlsActUs_cu16;
    const uint16 tiTstPlsIdleUs_cu16;
    const uint8  stTstFlgAbove_cu8;
    const uint8  stTstFlgBelow_cu8;
} rba_IoExtCj135_tiTstPls_tst;

/* Typedef for discrete diagnosis function data */
typedef struct
{
    const uint16  tiDiaActLtcy_cu16;
    const uint16  tiDiaIdleLtcy_cu16;
    const uint16  ctDiaRty_cu16;
    const boolean stDiaOutProt_cb;
} rba_IoExtCj135_disDiaData_tst;

/* Typedef for ADC trigger pulse description data */
typedef struct
{
    const uint32 tiAdcTrigMinUs_cu32;
    const uint32 tiAdcTrigOfsUs_cu32;
} rba_IoExtCj135_tiAdcTrig_tst;

/* Typedef for individual heater PWM slope shift data */
typedef struct
{
    const uint16 tiSftOfsEnterUs_cu16;
    const uint16 tiSftOfsLeaveUs_cu16;
} rba_IoExtCj135_tiSftPwm_tst;


#define  RBA_IOEXTCJ135_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/* Global post build selectable container */
typedef struct
{
    const uint8                                                                            numDev_cu8;        /* number of devices            */
    const uint8                                                                            stCallBackCfg_cu8; /* Call back Func configured flg*/
    const uint8                                                                            numSpan_cu8;       /* Sel Heater Period multiplier */
    const uint8                                                                            st_pwmAvgOn_cu8;   /* PWM averaging switch         */
    const uint32                                                                           tiIrqItvlMin_cu32; /* Lower tolerance IRQ dist     */
    const uint32                                                                           tiIrqItvlMax_cu32; /* Upper tolerance IRQ dist     */
    CONSTP2CONST(rba_IoExtCj135_tiTstPls_tst, AUTOMATIC, RBA_IOEXTCJ135_APPL_CONST)        tiTstPls_cpcast;   /* Test Pulse duration table ptr*/
    CONSTP2CONST(rba_IoExtCj135_disDiaData_tst, AUTOMATIC, RBA_IOEXTCJ135_APPL_CONST)      tiDiaLtcy_cpcast;  /* Ltcy of Disg Signal table ptr*/
    CONSTP2CONST(rba_IoExtCj135_tiAdcTrig_tst, AUTOMATIC, RBA_IOEXTCJ135_APPL_CONST)       tiAdcTrig_cpcast;  /* ADC trigger Data table ptr   */
    CONSTP2CONST(rba_IoExtCj135_tiSftPwm_tst, AUTOMATIC, RBA_IOEXTCJ135_APPL_CONST)        tiSlopeSft_cpcast; /* PWM slope shift offset tb ptr*/
    CONSTP2CONST(uint8,  AUTOMATIC, RBA_IOEXTCJ135_APPL_CONST)                             stHtrConfig_cpcau8;/* Config of Heater table       */
    CONSTP2CONST(rba_IoExtCj135_CdrvGetDiagInfo_tst, AUTOMATIC, RBA_IOEXTCJ135_APPL_CONST) callBack_cpcas;    /* ptr to call back function lst*/
} rba_IoExtCj135_Pb_tst;

#define  RBA_IOEXTCJ135_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CONST_32
#include RBA_IOEXTCJ135_MEMMAP_H

/*-------------------------------------------------------------------------------------------------------------------*/
/* usable Postbuild selection indexes                                                                                */
/*-------------------------------------------------------------------------------------------------------------------*/

extern CONST(rba_IoExtCj135_ConfigType, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_ConfigSet_4Cyl;


#define  RBA_IOEXTCJ135_STOP_SEC_CONST_32
#include RBA_IOEXTCJ135_MEMMAP_H



/*-------------------------------------------------------------------------------------------------------------------*/
/* Postbuild selection indexes according to AUTOSAR V 4.2.1                                                          */
/*-------------------------------------------------------------------------------------------------------------------*/

#define rba_IoExtCj135_Config                   rba_IoExtCj135_ConfigSet_4Cyl
#define rba_IoExtCj135_Config_4Cyl              rba_IoExtCj135_ConfigSet_4Cyl


/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for Diagnosis function Call Back Table                                                       */
/*-------------------------------------------------------------------------------------------------------------------*/

#define  RBA_IOEXTCJ135_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

extern CONST(rba_IoExtCj135_CdrvGetDiagInfo_tst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_CdrvGetDiagInfo_cast[RBA_IOEXTCJ135_NUM_DIA_CALL_BACK];

#define  RBA_IOEXTCJ135_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H


/* RBA_IOEXTCJ135_PBCFG_H */
#endif

/*! @} */

