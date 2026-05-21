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

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------
#include "rba_IoExtCj950_Prv.h"

#if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON)

#define  RBA_IOEXTCJ950_START_SEC_CONST_CONFIG_DATA_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

const rba_IoExtCj950_MscCmdCnt_tst rba_IoExtCj950_MscCmdCnt_cast[RBA_IOEXTCJ950_MAX_DEVICES]= 
{
    {
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_WR_CONREG1,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_WR_CONREG2,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_WR_CONREG3,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_WR_CONREG4,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_WR_CONREG4_ABE_IMPACT,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_WR_CONREG1516,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_WR_CONREG1516_TSTPLS,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_WR_RST,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_WR_START,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_RD_CONREGS,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_RD_DIAREGS,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_RD_CONFIG4,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_RD_PVMT_CONFIG,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_RD_PVMT,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_RD_DIAREG67
    },
    {
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_WR_CONREG1,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_WR_CONREG2,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_WR_CONREG3,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_WR_CONREG4,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_WR_CONREG4_ABE_IMPACT,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_WR_CONREG1516,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_WR_CONREG1516_TSTPLS,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_WR_RST,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_WR_START,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_RD_CONREGS,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_RD_DIAREGS,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_RD_CONFIG4,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_RD_PVMT_CONFIG,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_RD_PVMT,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_RD_DIAREG67
    },
    {
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_WR_CONREG1,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_WR_CONREG2,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_WR_CONREG3,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_WR_CONREG4,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_WR_CONREG4_ABE_IMPACT,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_WR_CONREG1516,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_WR_CONREG1516_TSTPLS,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_WR_RST,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_WR_START,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_RD_CONREGS,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_RD_DIAREGS,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_RD_CONFIG4,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_RD_PVMT_CONFIG,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_RD_PVMT,
        rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_RD_DIAREG67
    },
};

#define  RBA_IOEXTCJ950_STOP_SEC_CONST_CONFIG_DATA_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

/* Diagnosis Call back function definitions for all devices */
void rba_IoExtCJ950_01_Cfg_ReadDiag_SeqCallBack(void)
{
#ifdef rba_IoExtLib_Dev_Cj950
    rba_IoExtCj950_Prv_TstdFlag_MeasurementStart(1);
#endif
}
/* Out1516 Test Pulse Sequence Call back function for Device:1*/
void rba_IoExtCJ950_01_Cfg_WrConreg1516TstPls_SeqCallBack(void)
{
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
    rba_IoExtCj950_Prv_Out1516_TpCallback();
#endif
}
/* Diagnosis Call back function definitions for all devices */
void rba_IoExtCJ950_02_Cfg_ReadDiag_SeqCallBack(void)
{
#ifdef rba_IoExtLib_Dev_Cj950
    rba_IoExtCj950_Prv_TstdFlag_MeasurementStart(2);
#endif
}
/* Out1516 Test Pulse Sequence Call back function for Device:2*/
void rba_IoExtCJ950_02_Cfg_WrConreg1516TstPls_SeqCallBack(void)
{
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
    rba_IoExtCj950_Prv_Out1516_TpCallback();
#endif
}
/* Diagnosis Call back function definitions for all devices */
void rba_IoExtCJ950_03_Cfg_ReadDiag_SeqCallBack(void)
{
#ifdef rba_IoExtLib_Dev_Cj950
    rba_IoExtCj950_Prv_TstdFlag_MeasurementStart(3);
#endif
}
/* Out1516 Test Pulse Sequence Call back function for Device:3*/
void rba_IoExtCJ950_03_Cfg_WrConreg1516TstPls_SeqCallBack(void)
{
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
    rba_IoExtCj950_Prv_Out1516_TpCallback();
#endif
}


#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#endif

