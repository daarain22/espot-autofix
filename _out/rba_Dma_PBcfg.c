/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:$
* $Namespace_:$
* $Class_____:$
* $Name______:$
* $Variant___:$
* $Revision__:$
**********************************************************************************************************************
</BASDKey>*/

/**
 ***************************************************************************************************
 * \file
 ***************************************************************************************************
 */

/**
 * \addtogroup rba_Dma
 *  @{
 */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "rba_Dma.h"
#include "rba_Dma_PBcfg.h"
#include "rba_Reg.h"
#include RBA_REG_DMA_H
//#include "rba_Dma_Prv.h"

#define RBA_DMA_START_SEC_CONST_ENUM
#include "rba_Dma_MemMap.h"
rba_Dma_ConfigType const rba_Dma_Cfg_4Cyl = rba_Dma_Cfg_4Cyl_E;

#define RBA_DMA_STOP_SEC_CONST_ENUM
#include "rba_Dma_MemMap.h"

#define RBA_DMA_START_SEC_CONST_32
#include "rba_Dma_MemMap.h"
struct DmaRslvr_st const rba_Dma_Cfg_Rslvr_acst[RBA_DMA_NUM_IDS_E][RBA_DMA_NUM_PB_VRNT_E] =
{
    { { 0, 34, RBA_DMA_NUM_IDS_E },       },     // EpmHCrS_DMACh_First
    { { 0, 33, RBA_DMA_NUM_IDS_E },       },     // EpmHCrS_DMACh_Scnd
    { { 0, 32, RBA_DMA_NUM_IDS_E },       },     // EpmHCrS_DMACh_Thrd
    { { 0, 10, RBA_DMA_NUM_IDS_E },       },     // KnDet_Dma_Chn1
    { { 0, 24, RBA_DMA_NUM_IDS_E },       },     // KnDet_Dma_Chn1_WA1
    { { 0, 25, RBA_DMA_NUM_IDS_E },       },     // KnDet_Dma_Chn1_WA2
    { { 0, 30, RBA_DMA_NUM_IDS_E },       },     // KnDet_Dma_Chn1_WA3
    { { 0,  9, RBA_DMA_NUM_IDS_E },       },     // Spi_RbHwUnit3_Rx
    { { 0,  7, RBA_DMA_NUM_IDS_E },       },     // Spi_RbHwUnit3_Tx
    { { 0,  8, RBA_DMA_NUM_IDS_E },       },     // Spi_RbHwUnit3_Tx2
    { { 0,  6, RBA_DMA_NUM_IDS_E },       },     // Spi_RbHwUnit4_Rx
    { { 0,  4, RBA_DMA_NUM_IDS_E },       },     // Spi_RbHwUnit4_Tx
    { { 0,  5, RBA_DMA_NUM_IDS_E },       },     // Spi_RbHwUnit4_Tx2
    { { 0, 20, RBA_DMA_NUM_IDS_E },       },     // rba_Msc_HwUnit0_Us
    { { 0, 21, RBA_DMA_NUM_IDS_E },       },     // rba_Msc_HwUnit2_Us
};

#define RBA_DMA_STOP_SEC_CONST_32
#include "rba_Dma_MemMap.h"

#define RBA_DMA_START_SEC_CONST_8
#include "rba_Dma_MemMap.h"



#define RBA_DMA_STOP_SEC_CONST_8
#include "rba_Dma_MemMap.h"

/** @} */
