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

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "rba_IoExtCj135.h"
#include "rba_IoExtCj135_Prv.h"


/*
 **********************************************************************************************************************
 * Constant declaration
 **********************************************************************************************************************
 */


#define  RBA_IOEXTCJ135_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H
/*-------------------------------------------------------------------------------------------------------------------*/
/*  This tables define the test pulse signals depend on device index for the appropriate post build data set         */
/*-------------------------------------------------------------------------------------------------------------------*/


static CONST(rba_IoExtCj135_tiTstPls_tst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_4cyl_tiTstPls_cst[RBA_IOEXTCJ135_4CYL_NUM_DEV] =
{
    {500,    500,    0,    0} /* Device 0 */
};

#define  RBA_IOEXTCJ135_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H












#define  RBA_IOEXTCJ135_START_SEC_CONST_8
#include RBA_IOEXTCJ135_MEMMAP_H
/*-------------------------------------------------------------------------------------------------------------------*/
/*  This tables contains the Heater Configuration information depend on device index for the appropriate post build  */
/*  data set. The Upper Nibble of the value is the power stage type, the lower nibble is the polarity information    */
/*-------------------------------------------------------------------------------------------------------------------*/


static CONST(uint8, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_4cyl_HtrCfgInfo_cau8[RBA_IOEXTCJ135_4CYL_NUM_DEV] =
{
    0x10 /* Device 0 */
};

#define  RBA_IOEXTCJ135_STOP_SEC_CONST_8
#include RBA_IOEXTCJ135_MEMMAP_H

/*
 **********************************************************************************************************************
 * Variable declaration
 **********************************************************************************************************************
 */

#define  RBA_IOEXTCJ135_START_SEC_CONST_32
#include RBA_IOEXTCJ135_MEMMAP_H


/*-------------------------------------------------------------------------------------------------------------------*/
/* usable Postbuild selection indexes                                                                                */
/*-------------------------------------------------------------------------------------------------------------------*/

CONST(rba_IoExtCj135_ConfigType, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_ConfigSet_4Cyl = 1;


#define  RBA_IOEXTCJ135_STOP_SEC_CONST_32
#include RBA_IOEXTCJ135_MEMMAP_H


/*-------------------------------------------------------------------------------------------------------------------*/
/* Diagnosis function Call Back Table                                                                                */
/*-------------------------------------------------------------------------------------------------------------------*/

#define  RBA_IOEXTCJ135_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H
CONST(rba_IoExtCj135_CdrvGetDiagInfo_tst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_CdrvGetDiagInfo_cast[RBA_IOEXTCJ135_NUM_DIA_CALL_BACK]=
{
    { /* rba_IoExtCj135_ConfigSet_4Cyl Dev_0 */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalCdrv_rba_IoExtCj135_HtrCtrl0,
        &rba_IoExtCj950_CdrvGetDiagInfo
    }
};
#define  RBA_IOEXTCJ135_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*-------------------------------------------------------------------------------------------------------------------*/
/* post build data                                                                                                   */
/*-------------------------------------------------------------------------------------------------------------------*/

CONST(rba_IoExtCj135_Pb_tst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_Pb_cast[RBA_IOEXTCJ135_NUM_PB]=
{
    { /* [0] Dummy Data Set */
        0,
        0,
        1,
        0,
        9490,
        10490,
        NULL_PTR,
        NULL_PTR,
        NULL_PTR,
        NULL_PTR,
        NULL_PTR,
        NULL_PTR
    },
    { /* [1] rba_IoExtCj135_ConfigSet_4Cyl */
        RBA_IOEXTCJ135_4CYL_NUM_DEV,                                                         /* Number of Devices    */
        1,                                                                                   /* BIT: 00000001        */
        1,                                                                                   /* Default 100Hz        */
        0,                                                                                   /* Default PWM avg OFF  */
        9490,                                                                                /* min IRQ to IRQ time  */
        10490,                                                                               /* max IRQ to IRQ time  */
        &rba_IoExtCj135_4cyl_tiTstPls_cst[0],                                                /* ptr to act tp tab    */
        NULL_PTR,                                                                            /* no dis diag conf     */
        NULL_PTR,                                                                            /* no adc trigger conf  */
        NULL_PTR,                                                                            /* no slope sft conf    */
        &rba_IoExtCj135_4cyl_HtrCfgInfo_cau8[0],                                             /* ptr to htr cfg tab   */
        &rba_IoExtCj135_CdrvGetDiagInfo_cast[0]                                              /* ptr to dia func tab  */
    }
};


#define  RBA_IOEXTCJ135_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*-------------------------------------------------------------------------------------------------------------------*/
/* pointer to post build data structure                                                                              */
/*-------------------------------------------------------------------------------------------------------------------*/

P2CONST(rba_IoExtCj135_Pb_tst, AUTOMATIC, RBA_IOEXTCJ135_APPL_CONST) rba_IoExtCj135_Pb_pcst;

#define  RBA_IOEXTCJ135_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H


/*! @} */

