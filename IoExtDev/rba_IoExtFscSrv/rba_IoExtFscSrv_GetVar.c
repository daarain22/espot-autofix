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
 ***************************************************************************************************
</RBHead>*/

/*--------------------------------------------------------------------------------------------------------------------
 * Content
 *
 * rba_IoExtFscSrv_GetVersionInfo    - report autosar version info
 * rba_IoExtFscSrv_GetHWVersionInfo  - report HW version of the device
 * rba_IoExtFscSrv_GetSWVersionInfo  - report SW version of the devicedriver
 *--------------------------------------------------------------------------------------------------------------------
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_IoExtFscSrv.h"
#ifdef RBA_IOEXTFSCSRV_ACTIVE
#include "rba_IoExtFscSrv_Prv.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

/**
 *********************************************************************************************************************
 * \brief       rba_IoExtFscSrv_GetVersionInfo
 *
 *              return version info
 *
 *              buffer will be updated by the function with
 *              -vendor ID
 *              -module ID
 *              -SW version numbers (major, minor, and patch versions) of this module
 *
 * \param [in]  *VersionInfo_pst  - pointer to user buffer
 *
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
void rba_IoExtFscSrv_GetVersionInfo(Std_VersionInfoType *VersionInfo_pst)
{
    VersionInfo_pst->vendorID = RBA_IOEXTFSCSRV_VENDOR_ID;
    VersionInfo_pst->moduleID = RBA_IOEXTFSCSRV_MODULE_ID;
    VersionInfo_pst->sw_major_version = RBA_IOEXTFSCSRV_SW_MAJOR_VERSION;
    VersionInfo_pst->sw_minor_version = RBA_IOEXTFSCSRV_SW_MINOR_VERSION;
    VersionInfo_pst->sw_patch_version = RBA_IOEXTFSCSRV_SW_PATCH_VERSION;
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/**
 *********************************************************************************************************************
 * \brief       rba_IoExtFscSrv_GetHWVersionInfo
 *
 *              return device version info
 *
 * \param [in]  uint8     - device number (0 for the fist device)
 * \param [out] *sint32   - pointer to user buffer
 *                          buffer will be updated by the function with the chip id
 *
 *              +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 *              |31|  |  |  |  |  |  |  |  |  |  |  |  |  |  |16|15|  |  |  |  |  |  | 8| 7|  |  | 4| 3|  |  | 0|
 *              +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 *              | <---------------- 0 ------------------------> |    Device id          |  Mask id  |   Sw Id   |
 *              +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 *
 * eMGS625      e.g. 0x0000 9C 2 2
 * eMGS3325     e.g. 0x0000 AF 0 0
 *
 * \return      Std_ReturnType
 * \retval      E_OK     = no error
 * \retval      E_NOT_OK = error during execution
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
Std_ReturnType rba_IoExtFscSrv_GetHWVersionInfo(uint16   xDev_u16,
                                                sint32  *HWVersionInfo_ps32
                                               )
{
    Std_ReturnType    staExec_en = E_NOT_OK;
    /* ------------------------------------------------------------------------------------------------------------ */

    /* Make sure we are initialized */
    if ( RBA_IOEXTFSCSRV_STATE_INI2_DONE <= rba_IoExtFscSrv_stDriver_en )
    {
        /* Make sure we get valid input parameter */
        if (   ( rba_IoExtFscSrv_Pb_pcst->nrDev_u16 > xDev_u16 )
            && ( NULL_PTR != HWVersionInfo_ps32 )
           )
        {
            *HWVersionInfo_ps32 = (sint32)(rba_IoExtFscSrv_Pb_pcst->Dev_pa[xDev_u16].regIdent_u16 );
            staExec_en = E_OK;
        }

        if (E_OK != staExec_en)
        {
            /* -------------------------------------------------------------------------------------------------- */
            /* error during interface execution - set internal error bit                                          */
            /* - input parameter is out of range                                                                  */
            /* - interface called befor driver is ready                                                           */
            /* -------------------------------------------------------------------------------------------------- */
            rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_GET_HWVERSION_INFO,
                                            RBA_IOEXTFSCSRV_ERROR_GETVAR_POS);
        }
    } /* if ( RBA_IOEXTFSCSRV_STATE_INI2_DONE <= rba_IoExtFscSrv_stDriver_en ) */

    return(staExec_en);

}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/**
 *********************************************************************************************************************
 * \brief       rba_IoExtFscSrv_GetSWVersionInfo
 *
 *              return device version info
 *
 * \param [in]  *uint32  - pointer to user buffer
 *
 *              +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 *              |31|  |  |28|27|  |  |24|23|  |  |20|19|  |  |16|15|  |  |12|11|  |  | 8| 7|  |  | 4| 3|  |  | 0|
 *              +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 *              |           |           |          AUTOSAR VERSION          |          SOFTWARE VERSION         |
 *              |           | MINOR_H-+ |   MAYOR   |   MINOR   |   PATCH   |   MAYOR   | +-MINOR_L |   PATCH   |
 *                                    +---------------------------------------------------+    
 *
 *                             +--> autosar version 4.0.2
 * e.g.         0x0 1 402 200 -+
 *                             +--> driver version  2.10.0
 *
 * \return      Std_ReturnType
 * \retval      E_OK     = no error
 * \retval      E_NOT_OK = error during method execution
 **********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
Std_ReturnType rba_IoExtFscSrv_GetSWVersionInfo(sint32  * SWVersionInfo_ps32
                                               )
{
    Std_ReturnType    staExec_en = E_NOT_OK;
    /* ------------------------------------------------------------------------------------------------------------ */

    /* Make sure we get valid input parameter */
    if ( NULL_PTR != SWVersionInfo_ps32 )
    {
        /* return software version of the device driver */
        *SWVersionInfo_ps32  = (sint32)(   ( (uint32)(RBA_IOEXTFSCSRV_AR_RELEASE_MAJOR_VERSION    & 0x0fu) << 20u )
                                         | ( (uint32)(RBA_IOEXTFSCSRV_AR_RELEASE_MINOR_VERSION    & 0x0fu) << 16u )
                                         | ( (uint32)(RBA_IOEXTFSCSRV_AR_RELEASE_REVISION_VERSION & 0x0fu) << 12u )
                                         | ( (uint32)(RBA_IOEXTFSCSRV_SW_MAJOR_VERSION            & 0x0fu) <<  8u )
                                         | ( (uint32)(RBA_IOEXTFSCSRV_SW_MINOR_VERSION            & 0xf0u) << 20u ) 
                                         | ( (uint32)(RBA_IOEXTFSCSRV_SW_MINOR_VERSION            & 0x0fu) <<  4u )
                                         | ( (uint32)(RBA_IOEXTFSCSRV_SW_PATCH_VERSION            & 0x0fu) <<  0u )
                                       );
        staExec_en = E_OK;
    }

    if (E_OK != staExec_en)
    {
        /* -------------------------------------------------------------------------------------------------- */
        /* error during interface execution - set internal error bit                                          */
        /* - input parameter is out of range                                                                  */
        /* - interface called befor driver is ready                                                           */
        /* -------------------------------------------------------------------------------------------------- */
        rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_GET_SWVERSION_INFO,
                                        RBA_IOEXTFSCSRV_ERROR_GETVAR_POS);
    }

    return(staExec_en);

}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/* RBA_IOEXTFSCSRV_ACTIVE */
#endif
