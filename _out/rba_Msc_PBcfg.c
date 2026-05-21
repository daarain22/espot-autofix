/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/


/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/

#include "rba_Msc.h"
#include "rba_Msc_Prv.h"
#include "rba_Msc_Cfg_Prv.h"


/*
 ***********************************************************************************************************************
 * Constant configuration
 ***********************************************************************************************************************
*/

#define  RBA_MSC_START_SEC_CONST_FAST_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"
const rba_Msc_Prv_xCmdCfg_tst rba_Msc_Prv_xCmdCfg_aacst[rba_Msc_Cfg_nrPbCfg_e][RBA_MSC_CFG_NR_CMD_MAX] =
{
    // void                (* xCmdEndNotif_pfct)(void);
    // uint8 *             xUsBuf_pu8;
    // rba_Msc_xCmdVal_tuo xCmdInitVal_uo;
    // uint8               nrUsFrmMax_u8;
    // uint8               idxPrio_u8;
    // uint8               idxDev_u8;
    // uint8               idxHwUnit_u8;

    // command configuration for post build variant rba_Msc_ConfigSet_4Cyl
    {
        // command rba_IoExtCJ950_01_RD_CONFIG4 (ID 0)
        {
            NULL_PTR,
            &rba_Msc_Prv_xUsBuf_au8[0u],
            0x0210u,
            1u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_01,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_01_RD_CONREGS (ID 1)
        {
            NULL_PTR,
            &rba_Msc_Prv_xUsBuf_au8[1u],
            0x1E10u,
            4u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_01,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_01_RD_DIAREG67 (ID 2)
        {
            NULL_PTR,
            &rba_Msc_Prv_xUsBuf_au8[5u],
            0x00D3u,
            2u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_01,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_01_RD_DIAREGS (ID 3)
        {
            &rba_IoExtCJ950_01_Cfg_ReadDiag_SeqCallBack,
            &rba_Msc_Prv_xUsBuf_au8[7u],
            0x1F13u,
            5u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_01,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_01_RD_PVMT (ID 4)
        {
            NULL_PTR,
            &rba_Msc_Prv_xUsBuf_au8[12u],
            0x00D3u,
            2u,
            1u,
            rba_MscConf_rba_Msc_Dev_CJ950_01,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_01_RD_PVMT_CONFIG (ID 5)
        {
            NULL_PTR,
            &rba_Msc_Prv_xUsBuf_au8[14u],
            0x0210u,
            1u,
            1u,
            rba_MscConf_rba_Msc_Dev_CJ950_01,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_01_WR_CONREG1 (ID 6)
        {
            NULL_PTR,
            NULL_PTR,
            0x0001u,
            0u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_01,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_01_WR_CONREG1516 (ID 7)
        {
            NULL_PTR,
            NULL_PTR,
            0x0007u,
            0u,
            1u,
            rba_MscConf_rba_Msc_Dev_CJ950_01,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_01_WR_CONREG1516_TSTPLS (ID 8)
        {
            &rba_IoExtCJ950_01_Cfg_WrConreg1516TstPls_SeqCallBack,
            NULL_PTR,
            0x0007u,
            0u,
            1u,
            rba_MscConf_rba_Msc_Dev_CJ950_01,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_01_WR_CONREG2 (ID 9)
        {
            NULL_PTR,
            NULL_PTR,
            0x0002u,
            0u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_01,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_01_WR_CONREG3 (ID 10)
        {
            NULL_PTR,
            NULL_PTR,
            0x0004u,
            0u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_01,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_01_WR_CONREG4 (ID 11)
        {
            NULL_PTR,
            NULL_PTR,
            0x000Du,
            0u,
            1u,
            rba_MscConf_rba_Msc_Dev_CJ950_01,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_01_WR_CONREG4_ABE_IMPACT (ID 12)
        {
            NULL_PTR,
            NULL_PTR,
            0x000Du,
            0u,
            1u,
            rba_MscConf_rba_Msc_Dev_CJ950_01,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_01_WR_RST (ID 13)
        {
            NULL_PTR,
            NULL_PTR,
            0x0008u,
            0u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_01,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_01_WR_START (ID 14)
        {
            NULL_PTR,
            NULL_PTR,
            0x000Bu,
            0u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_01,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_02_RD_CONFIG4 (ID 15)
        {
            NULL_PTR,
            &rba_Msc_Prv_xUsBuf_au8[15u],
            0x0210u,
            1u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_02,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_02_RD_CONREGS (ID 16)
        {
            NULL_PTR,
            &rba_Msc_Prv_xUsBuf_au8[16u],
            0x1E10u,
            4u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_02,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_02_RD_DIAREG67 (ID 17)
        {
            NULL_PTR,
            &rba_Msc_Prv_xUsBuf_au8[20u],
            0x00D3u,
            2u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_02,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_02_RD_DIAREGS (ID 18)
        {
            &rba_IoExtCJ950_02_Cfg_ReadDiag_SeqCallBack,
            &rba_Msc_Prv_xUsBuf_au8[22u],
            0x1F13u,
            5u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_02,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_02_RD_PVMT (ID 19)
        {
            NULL_PTR,
            &rba_Msc_Prv_xUsBuf_au8[27u],
            0x00D3u,
            2u,
            1u,
            rba_MscConf_rba_Msc_Dev_CJ950_02,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_02_RD_PVMT_CONFIG (ID 20)
        {
            NULL_PTR,
            &rba_Msc_Prv_xUsBuf_au8[29u],
            0x0210u,
            1u,
            1u,
            rba_MscConf_rba_Msc_Dev_CJ950_02,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_02_WR_CONREG1 (ID 21)
        {
            NULL_PTR,
            NULL_PTR,
            0x0001u,
            0u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_02,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_02_WR_CONREG1516 (ID 22)
        {
            NULL_PTR,
            NULL_PTR,
            0x0007u,
            0u,
            1u,
            rba_MscConf_rba_Msc_Dev_CJ950_02,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_02_WR_CONREG1516_TSTPLS (ID 23)
        {
            &rba_IoExtCJ950_02_Cfg_WrConreg1516TstPls_SeqCallBack,
            NULL_PTR,
            0x0007u,
            0u,
            1u,
            rba_MscConf_rba_Msc_Dev_CJ950_02,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_02_WR_CONREG2 (ID 24)
        {
            NULL_PTR,
            NULL_PTR,
            0x0002u,
            0u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_02,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_02_WR_CONREG3 (ID 25)
        {
            NULL_PTR,
            NULL_PTR,
            0x0004u,
            0u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_02,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_02_WR_CONREG4 (ID 26)
        {
            NULL_PTR,
            NULL_PTR,
            0x000Du,
            0u,
            1u,
            rba_MscConf_rba_Msc_Dev_CJ950_02,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_02_WR_CONREG4_ABE_IMPACT (ID 27)
        {
            NULL_PTR,
            NULL_PTR,
            0x000Du,
            0u,
            1u,
            rba_MscConf_rba_Msc_Dev_CJ950_02,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_02_WR_RST (ID 28)
        {
            NULL_PTR,
            NULL_PTR,
            0x0008u,
            0u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_02,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_02_WR_START (ID 29)
        {
            NULL_PTR,
            NULL_PTR,
            0x000Bu,
            0u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_02,
            RBA_MSC_CFG_HWUNIT_MSC0,
        },
        // command rba_IoExtCJ950_03_RD_CONFIG4 (ID 30)
        {
            NULL_PTR,
            &rba_Msc_Prv_xUsBuf_au8[30u],
            0x0210u,
            1u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_03,
            RBA_MSC_CFG_HWUNIT_MSC2,
        },
        // command rba_IoExtCJ950_03_RD_CONREGS (ID 31)
        {
            NULL_PTR,
            &rba_Msc_Prv_xUsBuf_au8[31u],
            0x1E10u,
            4u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_03,
            RBA_MSC_CFG_HWUNIT_MSC2,
        },
        // command rba_IoExtCJ950_03_RD_DIAREG67 (ID 32)
        {
            NULL_PTR,
            &rba_Msc_Prv_xUsBuf_au8[35u],
            0x00D3u,
            2u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_03,
            RBA_MSC_CFG_HWUNIT_MSC2,
        },
        // command rba_IoExtCJ950_03_RD_DIAREGS (ID 33)
        {
            &rba_IoExtCJ950_03_Cfg_ReadDiag_SeqCallBack,
            &rba_Msc_Prv_xUsBuf_au8[37u],
            0x1F13u,
            5u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_03,
            RBA_MSC_CFG_HWUNIT_MSC2,
        },
        // command rba_IoExtCJ950_03_RD_PVMT (ID 34)
        {
            NULL_PTR,
            &rba_Msc_Prv_xUsBuf_au8[42u],
            0x00D3u,
            2u,
            1u,
            rba_MscConf_rba_Msc_Dev_CJ950_03,
            RBA_MSC_CFG_HWUNIT_MSC2,
        },
        // command rba_IoExtCJ950_03_RD_PVMT_CONFIG (ID 35)
        {
            NULL_PTR,
            &rba_Msc_Prv_xUsBuf_au8[44u],
            0x0210u,
            1u,
            1u,
            rba_MscConf_rba_Msc_Dev_CJ950_03,
            RBA_MSC_CFG_HWUNIT_MSC2,
        },
        // command rba_IoExtCJ950_03_WR_CONREG1 (ID 36)
        {
            NULL_PTR,
            NULL_PTR,
            0x0001u,
            0u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_03,
            RBA_MSC_CFG_HWUNIT_MSC2,
        },
        // command rba_IoExtCJ950_03_WR_CONREG1516 (ID 37)
        {
            NULL_PTR,
            NULL_PTR,
            0x0007u,
            0u,
            1u,
            rba_MscConf_rba_Msc_Dev_CJ950_03,
            RBA_MSC_CFG_HWUNIT_MSC2,
        },
        // command rba_IoExtCJ950_03_WR_CONREG1516_TSTPLS (ID 38)
        {
            &rba_IoExtCJ950_03_Cfg_WrConreg1516TstPls_SeqCallBack,
            NULL_PTR,
            0x0007u,
            0u,
            1u,
            rba_MscConf_rba_Msc_Dev_CJ950_03,
            RBA_MSC_CFG_HWUNIT_MSC2,
        },
        // command rba_IoExtCJ950_03_WR_CONREG2 (ID 39)
        {
            NULL_PTR,
            NULL_PTR,
            0x0002u,
            0u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_03,
            RBA_MSC_CFG_HWUNIT_MSC2,
        },
        // command rba_IoExtCJ950_03_WR_CONREG3 (ID 40)
        {
            NULL_PTR,
            NULL_PTR,
            0x0004u,
            0u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_03,
            RBA_MSC_CFG_HWUNIT_MSC2,
        },
        // command rba_IoExtCJ950_03_WR_CONREG4 (ID 41)
        {
            NULL_PTR,
            NULL_PTR,
            0x000Du,
            0u,
            1u,
            rba_MscConf_rba_Msc_Dev_CJ950_03,
            RBA_MSC_CFG_HWUNIT_MSC2,
        },
        // command rba_IoExtCJ950_03_WR_CONREG4_ABE_IMPACT (ID 42)
        {
            NULL_PTR,
            NULL_PTR,
            0x000Du,
            0u,
            1u,
            rba_MscConf_rba_Msc_Dev_CJ950_03,
            RBA_MSC_CFG_HWUNIT_MSC2,
        },
        // command rba_IoExtCJ950_03_WR_RST (ID 43)
        {
            NULL_PTR,
            NULL_PTR,
            0x0008u,
            0u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_03,
            RBA_MSC_CFG_HWUNIT_MSC2,
        },
        // command rba_IoExtCJ950_03_WR_START (ID 44)
        {
            NULL_PTR,
            NULL_PTR,
            0x000Bu,
            0u,
            0u,
            rba_MscConf_rba_Msc_Dev_CJ950_03,
            RBA_MSC_CFG_HWUNIT_MSC2,
        },
    },
};
#define  RBA_MSC_STOP_SEC_CONST_FAST_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"


#define  RBA_MSC_START_SEC_CONST_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"
const rba_Msc_Prv_xSigCfg_tst rba_Msc_Prv_xSigCfg_aacst[rba_Msc_Cfg_nrPbCfg_e][RBA_MSC_CFG_NR_SIG_MAX] =
{
    // volatile uint32 *   adrDataReg_pvu32;
    // uint32              mskDataReg_u32;
    // volatile uint32 *   adrMuxReg_pvu32;
    // uint32              mskMuxReg_u32;

    // signal configuration for post build variant rba_Msc_ConfigSet_4Cyl
    {
        // signal A_S_LDP (ID 0)
        {
            &MSC0.DD,
            0x00000004uL,
            NULL_PTR,
            0x00000000uL,
        },
        // signal DUMMY_A_P_AVSA_1A (ID 1)
        {
            &MSC2.DD,
            0x00000004uL,
            NULL_PTR,
            0x00000000uL,
        },
        // signal DUMMY_A_P_AVSA_1B (ID 2)
        {
            &MSC2.DD,
            0x00000008uL,
            NULL_PTR,
            0x00000000uL,
        },
        // signal DUMMY_A_P_AVSA_2A (ID 3)
        {
            &MSC2.DD,
            0x00000010uL,
            NULL_PTR,
            0x00000000uL,
        },
        // signal DUMMY_A_P_AVSA_2B (ID 4)
        {
            &MSC2.DD,
            0x00000020uL,
            NULL_PTR,
            0x00000000uL,
        },
        // signal DUMMY_A_P_AVSA_3A (ID 5)
        {
            &MSC2.DD,
            0x00000400uL,
            NULL_PTR,
            0x00000000uL,
        },
        // signal DUMMY_A_P_AVSA_3B (ID 6)
        {
            &MSC2.DD,
            0x00000800uL,
            NULL_PTR,
            0x00000000uL,
        },
        // signal DUMMY_A_P_AVSA_4A (ID 7)
        {
            &MSC2.DD,
            0x00001000uL,
            NULL_PTR,
            0x00000000uL,
        },
        // signal DUMMY_A_P_AVSA_4B (ID 8)
        {
            &MSC2.DD,
            0x00002000uL,
            NULL_PTR,
            0x00000000uL,
        },
        // signal DUMMY_ColdStartValve_PS (ID 9)
        {
            &MSC0.DD,
            0x00001000uL,
            NULL_PTR,
            0x00000000uL,
        },
        // signal DUMMY_HFM_PS (ID 10)
        {
            &MSC0.DD,
            0x80000000uL,
            NULL_PTR,
            0x00000000uL,
        },
        // signal DUMMY_P_WGV (ID 11)
        {
            &MSC0.DD,
            0x00000800uL,
            NULL_PTR,
            0x00000000uL,
        },
        // signal EMDmp0_O_D (ID 12)
        {
            &MSC0.DD,
            0x00000100uL,
            NULL_PTR,
            0x00000000uL,
        },
        // signal EMDmp1_O_D (ID 13)
        {
            &MSC0.DD,
            0x00000200uL,
            NULL_PTR,
            0x00000000uL,
        },
        // signal EngSpd_O_P (ID 14)
        {
            &MSC0.DD,
            0x00000080uL,
            &MSC0.DSDSL,
            0x0000C000uL,
        },
        // signal Fan0_O_P (ID 15)
        {
            &MSC0.DD,
            0x00008000uL,
            &MSC0.DSDSL,
            0xC0000000uL,
        },
        // signal HEGO_adS2B1HtrPs (ID 16)
        {
            &MSC0.DD,
            0x00010000uL,
            NULL_PTR,
            0x00000000uL,
        },
        // signal KPE_O_P (ID 17)
        {
            &MSC0.DD,
            0x00800000uL,
            &MSC0.DSDSH,
            0x0000C000uL,
        },
        // signal OILPCTL_O_D (ID 18)
        {
            &MSC0.DD,
            0x01000000uL,
            NULL_PTR,
            0x00000000uL,
        },
        // signal P_LBK (ID 19)
        {
            &MSC0.DD,
            0x00000040uL,
            NULL_PTR,
            0x00000000uL,
        },
        // signal P_SUV (ID 20)
        {
            &MSC0.DD,
            0x10000000uL,
            NULL_PTR,
            0x00000000uL,
        },
        // signal P_TEV (ID 21)
        {
            &MSC0.DD,
            0x00000010uL,
            &MSC0.DSDSL,
            0x00000300uL,
        },
        // signal PortPhaIntkB1 (ID 22)
        {
            &MSC0.DD,
            0x00000001uL,
            &MSC0.DSDSL,
            0x00000003uL,
        },
        // signal rba_IoExtCj135_HtrCtrl0 (ID 23)
        {
            &MSC0.DD,
            0x00000002uL,
            &MSC0.DSDSL,
            0x0000000CuL,
        },
    },
};
#define  RBA_MSC_STOP_SEC_CONST_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"


#define  RBA_MSC_START_SEC_CONST_FAST_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"
const rba_Msc_Prv_xHwUnitCfg_tst rba_Msc_Prv_xHwUnitCfg_aacst[rba_Msc_Cfg_nrPbCfg_e][RBA_MSC_CFG_NR_HWUNIT_MAX] =
{
    // rba_Reg_MSC_tst *  adrHwUnit_pst;
    // uint32 *           adrDmaUsBuf_pu32;
    // uint32             regOcrIni_u32;
    // uint32             regOcrPostPortIni_u32;
    // uint32             regDd_u32;
    // uint32             regDsdsl_u32;
    // uint32             regDsdsh_u32;
    // uint32             regDsc_u32;
    // uint32             regDsce_u32;
    // uint32             regDss_u32;
    // uint32             regFdr_u32;
    // rba_Dma_Id_ten     idxDma_en;
    // uint8              idxPhyHwUnit_u8;

    // HW unit configuration for post build variant rba_Msc_ConfigSet_4Cyl
    {
        // HW unit MSC0 (ID 0)
        {
            &MSC0,
            &rba_Msc_Prv_xDmaUsBufHwUnit0_au32[0u],
            (  (0uL << RBA_REG_MSC_OCR_CLP_POS)
             | (1uL << RBA_REG_MSC_OCR_CSH_POS)
             | (0uL << RBA_REG_MSC_OCR_CSL_POS)
             | (1uL << RBA_REG_MSC_OCR_CSLP_POS)
             | (0uL << RBA_REG_MSC_OCR_ILP_POS)
             | (2uL << RBA_REG_MSC_OCR_SDISEL_POS)
             | (0uL << RBA_REG_MSC_OCR_SLP_POS)),
            (  (1uL << RBA_REG_MSC_OCR_CLKCTRL_POS)
             | (0uL << RBA_REG_MSC_OCR_CLP_POS)
             | (1uL << RBA_REG_MSC_OCR_CSH_POS)
             | (0uL << RBA_REG_MSC_OCR_CSL_POS)
             | (1uL << RBA_REG_MSC_OCR_CSLP_POS)
             | (0uL << RBA_REG_MSC_OCR_ILP_POS)
             | (2uL << RBA_REG_MSC_OCR_SDISEL_POS)
             | (0uL << RBA_REG_MSC_OCR_SLP_POS)),
            0x6EFFE5F9uL,
            0x8000820AuL,
            0x00008000uL,
            (  (1uL << RBA_REG_MSC_DSC_ENSELH_POS)
             | (1uL << RBA_REG_MSC_DSC_ENSELL_POS)
             | (0uL << RBA_REG_MSC_DSC_NBC_POS)
             | (16uL << RBA_REG_MSC_DSC_NDBH_POS)
             | (16uL << RBA_REG_MSC_DSC_NDBL_POS)
             | (0uL << RBA_REG_MSC_DSC_PPD_POS)
             | (1uL << RBA_REG_MSC_DSC_TM_POS)),
            (1uL << RBA_REG_MSC_DSCE_CDCM_POS),
            (0uL << RBA_REG_MSC_DSS_NPTF_POS),
            (  (1uL << RBA_REG_MSC_FDR_DM_POS)
             | (1021uL << RBA_REG_MSC_FDR_STEP_POS)),
            rba_Dma_rba_Msc_HwUnit0_Us,
            0u,
        },
        // HW unit MSC2 (ID 1)
        {
            &MSC2,
            &rba_Msc_Prv_xDmaUsBufHwUnit2_au32[0u],
            (  (0uL << RBA_REG_MSC_OCR_CLP_POS)
             | (0uL << RBA_REG_MSC_OCR_CSL_POS)
             | (1uL << RBA_REG_MSC_OCR_CSLP_POS)
             | (0uL << RBA_REG_MSC_OCR_ILP_POS)
             | (0uL << RBA_REG_MSC_OCR_SDISEL_POS)
             | (0uL << RBA_REG_MSC_OCR_SLP_POS)),
            (  (1uL << RBA_REG_MSC_OCR_CLKCTRL_POS)
             | (0uL << RBA_REG_MSC_OCR_CLP_POS)
             | (0uL << RBA_REG_MSC_OCR_CSL_POS)
             | (1uL << RBA_REG_MSC_OCR_CSLP_POS)
             | (0uL << RBA_REG_MSC_OCR_ILP_POS)
             | (0uL << RBA_REG_MSC_OCR_SDISEL_POS)
             | (0uL << RBA_REG_MSC_OCR_SLP_POS)),
            0x0000C3C3uL,
            0x00000000uL,
            0x00000000uL,
            (  (0uL << RBA_REG_MSC_DSC_ENSELH_POS)
             | (1uL << RBA_REG_MSC_DSC_ENSELL_POS)
             | (0uL << RBA_REG_MSC_DSC_NBC_POS)
             | (0uL << RBA_REG_MSC_DSC_NDBH_POS)
             | (16uL << RBA_REG_MSC_DSC_NDBL_POS)
             | (0uL << RBA_REG_MSC_DSC_PPD_POS)
             | (1uL << RBA_REG_MSC_DSC_TM_POS)),
            (1uL << RBA_REG_MSC_DSCE_CDCM_POS),
            (0uL << RBA_REG_MSC_DSS_NPTF_POS),
            (  (1uL << RBA_REG_MSC_FDR_DM_POS)
             | (1021uL << RBA_REG_MSC_FDR_STEP_POS)),
            rba_Dma_rba_Msc_HwUnit2_Us,
            2u,
        },
    },
};
#define  RBA_MSC_STOP_SEC_CONST_FAST_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"


#define  RBA_MSC_START_SEC_CONST_FAST_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"
const rba_Msc_Prv_xDevCfg_tst rba_Msc_Prv_xDevCfg_aacst[rba_Msc_Cfg_nrPbCfg_e][RBA_MSC_CFG_NR_DEV_MAX] =
{
    // uint32  regOcr_u32;
    // uint32  regDsc_u32;
    // uint32  regUsr_u32;

    // device configuration for post build variant rba_Msc_ConfigSet_4Cyl
    {
        // device CJ950_01 (ID 0)
        {
            (  (1uL << RBA_REG_MSC_OCR_CLKCTRL_POS)
             | (0uL << RBA_REG_MSC_OCR_CLP_POS)
             | (0uL << RBA_REG_MSC_OCR_CSC_POS)
             | (1uL << RBA_REG_MSC_OCR_CSH_POS)
             | (0uL << RBA_REG_MSC_OCR_CSL_POS)
             | (1uL << RBA_REG_MSC_OCR_CSLP_POS)
             | (0uL << RBA_REG_MSC_OCR_ILP_POS)
             | (2uL << RBA_REG_MSC_OCR_SDISEL_POS)
             | (0uL << RBA_REG_MSC_OCR_SLP_POS)),
            (  (1uL << RBA_REG_MSC_DSC_ENSELH_POS)
             | (1uL << RBA_REG_MSC_DSC_ENSELL_POS)
             | (16uL << RBA_REG_MSC_DSC_NBC_POS)
             | (16uL << RBA_REG_MSC_DSC_NDBH_POS)
             | (16uL << RBA_REG_MSC_DSC_NDBL_POS)
             | (0uL << RBA_REG_MSC_DSC_PPD_POS)
             | (1uL << RBA_REG_MSC_DSC_TM_POS)),
            (  (0uL << RBA_REG_MSC_USR_PCTR_POS)
             | (0uL << RBA_REG_MSC_USR_UFT_POS)
             | (6uL << RBA_REG_MSC_USR_URR_POS)),
        },
        // device CJ950_02 (ID 1)
        {
            (  (1uL << RBA_REG_MSC_OCR_CLKCTRL_POS)
             | (0uL << RBA_REG_MSC_OCR_CLP_POS)
             | (1uL << RBA_REG_MSC_OCR_CSC_POS)
             | (1uL << RBA_REG_MSC_OCR_CSH_POS)
             | (0uL << RBA_REG_MSC_OCR_CSL_POS)
             | (1uL << RBA_REG_MSC_OCR_CSLP_POS)
             | (0uL << RBA_REG_MSC_OCR_ILP_POS)
             | (2uL << RBA_REG_MSC_OCR_SDISEL_POS)
             | (0uL << RBA_REG_MSC_OCR_SLP_POS)),
            (  (1uL << RBA_REG_MSC_DSC_ENSELH_POS)
             | (1uL << RBA_REG_MSC_DSC_ENSELL_POS)
             | (16uL << RBA_REG_MSC_DSC_NBC_POS)
             | (16uL << RBA_REG_MSC_DSC_NDBH_POS)
             | (16uL << RBA_REG_MSC_DSC_NDBL_POS)
             | (0uL << RBA_REG_MSC_DSC_PPD_POS)
             | (1uL << RBA_REG_MSC_DSC_TM_POS)),
            (  (0uL << RBA_REG_MSC_USR_PCTR_POS)
             | (0uL << RBA_REG_MSC_USR_UFT_POS)
             | (6uL << RBA_REG_MSC_USR_URR_POS)),
        },
        // device CJ950_03 (ID 2)
        {
            (  (1uL << RBA_REG_MSC_OCR_CLKCTRL_POS)
             | (0uL << RBA_REG_MSC_OCR_CLP_POS)
             | (0uL << RBA_REG_MSC_OCR_CSC_POS)
             | (0uL << RBA_REG_MSC_OCR_CSL_POS)
             | (1uL << RBA_REG_MSC_OCR_CSLP_POS)
             | (0uL << RBA_REG_MSC_OCR_ILP_POS)
             | (0uL << RBA_REG_MSC_OCR_SDISEL_POS)
             | (0uL << RBA_REG_MSC_OCR_SLP_POS)),
            (  (0uL << RBA_REG_MSC_DSC_ENSELH_POS)
             | (1uL << RBA_REG_MSC_DSC_ENSELL_POS)
             | (16uL << RBA_REG_MSC_DSC_NBC_POS)
             | (0uL << RBA_REG_MSC_DSC_NDBH_POS)
             | (16uL << RBA_REG_MSC_DSC_NDBL_POS)
             | (0uL << RBA_REG_MSC_DSC_PPD_POS)
             | (1uL << RBA_REG_MSC_DSC_TM_POS)),
            (  (0uL << RBA_REG_MSC_USR_PCTR_POS)
             | (0uL << RBA_REG_MSC_USR_UFT_POS)
             | (6uL << RBA_REG_MSC_USR_URR_POS)),
        },
    },
};
#define  RBA_MSC_STOP_SEC_CONST_FAST_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"


#define  RBA_MSC_START_SEC_CONST_SLOW_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"
const rba_Msc_ConfigType rba_Msc_ConfigSet_4Cyl = rba_Msc_Cfg_rba_Msc_ConfigSet_4Cyl_e;
#define  RBA_MSC_STOP_SEC_CONST_SLOW_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"


// interim DMA upstream buffers
RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint32, rba_Msc_Prv_xDmaUsBufHwUnit0_au32[5u]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint32, rba_Msc_Prv_xDmaUsBufHwUnit2_au32[5u]);


// ISR wrappers needed to call the same ISR code with a parameter for each HW unit
#define  RBA_MSC_START_SEC_CODE_FAST
#include "rba_Msc_Cfg_MemMap.h"

// ISR wrapper for MSC0
void rba_Msc_HwUnit0_Isr_Proc(void)
{
    rba_Msc_Prv_Hndlr(RBA_MSC_CFG_HWUNIT_MSC0);
}

// ISR wrapper for MSC2
void rba_Msc_HwUnit2_Isr_Proc(void)
{
    rba_Msc_Prv_Hndlr(RBA_MSC_CFG_HWUNIT_MSC2);
}
#define  RBA_MSC_STOP_SEC_CODE_FAST
#include "rba_Msc_Cfg_MemMap.h"


/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
