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
 * $Domain____:BASD$
 * $Namespace_:\Comp\Fls$
 * $Class_____:C$
 * $Name______:Fls_Rb_Det$
 * $Variant___:AR40.3.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/**
 **********************************************************************************************************************
 * \moduledescription
 *           AUTOSAR FLS
 *           According to Document Version 3.0.0, Part of Release 4.0, Revision 2
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "Fls.h"
#if(FLS_DEV_ERROR_DETECT != FALSE)
    #include "Det.h"
#include "Fls_Prv.h"


/**
 *********************************************************************
 * Fls_Rb_DetCheckAdrRange(): Check for address outside configured boundary
 *
 * \param   ApiId_u8        : ID of API service in which error is detected
 * \param   Fls_ModuleIdx_u8: Fls module index
 * \return  status of check
 * \retval  E_OK    : status OK
 * \retval  E_NOT_OK: status not OK
 * \seealso
 * \usedresources
 *********************************************************************
 */
Std_ReturnType Fls_Rb_DetCheckAdrRange(uint8 ApiId_u8, uint8 Fls_ModuleIdx_u8)
{
    /* Verify user address range */
    if(Fls_ModuleIdx_u8 == FLS_RB_ST_ADDR_ERR_E)
    {
        /* Report error to DET */
        Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, ApiId_u8, FLS_E_PARAM_ADDRESS);

        return(E_NOT_OK);
    }
    else
    {
        return E_OK;
    }
}


/**
 *********************************************************************
 * Fls_Rb_DetCheckLength(): Check for length outside configured boundary
 *
 * \param   ApiId_u8        : ID of API service in which error is detected
 * \param   Fls_ModuleIdx_u8: Fls module index
 * \return  status of check
 * \retval  E_OK    : status OK
 * \retval  E_NOT_OK: status not OK
 * \seealso
 * \usedresources
 *********************************************************************
 */
Std_ReturnType Fls_Rb_DetCheckLength(uint8 ApiId_u8, uint8 Fls_ModuleIdx_u8)
{
    /* Verify user length */
    if(Fls_ModuleIdx_u8 == FLS_RB_ST_LENGTH_ERR_E)
    {
        /* Report error to DET */
        Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, ApiId_u8, FLS_E_PARAM_LENGTH);

        return(E_NOT_OK);
    }
    else
    {
        return E_OK;
    }
}


/**
 *********************************************************************
 * Fls_Rb_DetCheckBusy(): Check if Fls is busy already
 *
 * \param   ApiId_u8            : ID of API service in which error is detected
 * \param   Fls_ModuleIdx_u8: Fls module index
 * \return  status of check
 * \retval  E_OK    : status OK
 * \retval  E_NOT_OK: status not OK
 * \seealso
 * \usedresources
 *********************************************************************
 */
Std_ReturnType Fls_Rb_DetCheckBusy(uint8 ApiId_u8, uint8 Fls_ModuleIdx_u8)
{
    #ifndef RBA_FLSTI_FLASH
    /* In TI Flash, due to support of suspend feature on the EEPROM bank FEE driver can re-issue an another new request only after suspension 
       of current order although FLS driver is currently busy. This is already known behaviour hence DET check can be bypassed in this case */
    /* Check whether the FLS is currently available (the same user needs to wait until the previous order is finished */
    if((Fls_stMain != MEMIF_IDLE) &&
	   (Fls_Rb_Order_st[Fls_ModuleIdx_u8].OrderType_en != FLS_RB_NO_ORDER_E))
    {
        /* Report error to DET */
        Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, ApiId_u8, FLS_E_BUSY);

        return(E_NOT_OK);       
    }
    else
    #endif
    {
        return E_OK;
    }
}


/**
 *********************************************************************
 * Fls_Rb_DetCheckInit(): Check if Fls is not already initialized
 *
 * \param   ApiId_u8 : ID of API service in which error is detected
 * \return  status of check
 * \retval  E_OK    : status OK
 * \retval  E_NOT_OK: status not OK
 * \seealso
 * \usedresources
 *********************************************************************
 */
Std_ReturnType Fls_Rb_DetCheckInit(uint8 ApiId_u8)
{
    /* Check whether the module initialization was passed successfully */
    if(Fls_stMain == MEMIF_UNINIT)
    {
        /* Report error to DET */
        Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, ApiId_u8, FLS_E_UNINIT);

        return(E_NOT_OK);
    }
    else
    {
        return E_OK;
    }
}


/**
 *********************************************************************
 * Fls_Rb_DetCheckAdrPtr(): Check if passed address pointer is NULL
 *
 * \param   ApiId_u8        : ID of API service in which error is detected
 * \param   TargetAddressPtr: Constant pointer to target address
 * \return  status of check
 * \retval  E_OK    : status OK
 * \retval  E_NOT_OK: status not OK
 * \seealso
 * \usedresources
 *********************************************************************
 */
Std_ReturnType Fls_Rb_DetCheckAdrPtr(uint8 ApiId_u8, const uint8* TargetAddressPtr_cpu8)
{
    #ifndef RBA_FLSTI_FLASH
    /* In TI Flash, FLS driver performs a special sequence to over program an already successfully programmed page. In order to achieve this FLS driver
     * will internally switch the mode from regular auto ECC mode to DATA only mode so that over programming possibility is intentionally allowed */
    /* Check whether the given data buffer pointer is a NULL pointer */
    if(TargetAddressPtr_cpu8 == NULL_PTR)
    {
        /* Report error to DET */
        Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, ApiId_u8, FLS_E_PARAM_DATA);

        return(E_NOT_OK);
    }
    else
    #endif
    {
        return E_OK;
    }
}


/**
 *********************************************************************
 * Fls_Rb_DetAdrAlignment(): Check if passed address is not as per
 * required alignment by hardware used
 *
 * \param   ApiId_u8        : ID of API service in which error is detected
 * \param   ModuleIdx_u8    : Index of configured module
 * \param   TargetAddress_uo: Target address
 * \return  status of check
 * \retval  E_OK    : status OK
 * \retval  E_NOT_OK: status not OK
 * \seealso
 * \usedresources
 *********************************************************************
 */
Std_ReturnType Fls_Rb_DetCheckAdrAlignment(uint8 ApiId_u8, uint8 ModuleIdx_u8, Fls_AddressType TargetAddress_uo)
{
    /* Check whether the given address is page aligned */
    if(TargetAddress_uo %  Fls_ConfigTypes_cast[ModuleIdx_u8].Fls_SectorDescriptor_pcst->Fls_PageSize_u32)
    {
        /* Report error to DET */
        Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, ApiId_u8, FLS_E_PARAM_ADDRESS);

        return(E_NOT_OK);
    }
    else
    {
        return E_OK;
    }
}


/**
 *********************************************************************
 * Fls_Rb_DetCheckSector(): Check addresses for sector.
 *
 * Check if the given start and end addresses fit to the sector start
 * and end addresses of the corresponding flash module.
 *
 * \param    ApiId_u8           : ID of API service in which error is detected
 * \param    Fls_ModuleIdx_u8   : Index of configured module
 * \param    StartAddress_uo    : Start Address
 * \param    Length_uo          : Length
 * \return   Status of sector check
 * \retval   E_OK        : Parameters valid
 * \retval   E_NOT_OK    : Parameters not valid
 * \seealso
 * \usedresources
 *********************************************************************
*/
Std_ReturnType Fls_Rb_DetCheckSector(uint8 ApiId_u8, uint8 Fls_ModuleIdx_u8,
                                     Fls_AddressType StartAddress_uo,
                                     Fls_LengthType Length_uo)
{
    Std_ReturnType stReturn_u8  = E_NOT_OK;
    boolean stLengthExceeded_b  = TRUE;
    boolean stStartFound_b      = FALSE;
    uint32 ctIndex_u32;
    uint32 ctSector_u32;

    /* Loop through configured flash types (NULL pointer indicates end of list)  */
    for (ctIndex_u32 = 0ul;
        (Fls_ConfigTypes_cast[Fls_ModuleIdx_u8].Fls_SectorDescriptor_pcst[ctIndex_u32]
                                               .Fls_NumberOfSectors_u16 != 0);
         ctIndex_u32++)
    {
        /* Loop through number of sectors with the same size */
        for (ctSector_u32 = 0ul;
            (ctSector_u32 < (uint32)Fls_ConfigTypes_cast[Fls_ModuleIdx_u8].Fls_SectorDescriptor_pcst[ctIndex_u32]
                                                                            .Fls_NumberOfSectors_u16);
             ctSector_u32++)
        {
            /* If start address == sector start address + logical sector size * ctSector */
            if((StartAddress_uo ==
                ((Fls_AddressType)Fls_ConfigTypes_cast[Fls_ModuleIdx_u8].Fls_SectorDescriptor_pcst[ctIndex_u32]
                                                                          .Fls_SectorStartAddress_u32 +
                 (ctSector_u32 * Fls_ConfigTypes_cast[Fls_ModuleIdx_u8].Fls_SectorDescriptor_pcst[ctIndex_u32]
                                                                          .Fls_SectorSize_u32))))
            {
                /* Start address is correct */
                stStartFound_b = TRUE;

                /* If StartAddress + Length <= Base address + Total size */
                if((StartAddress_uo + (Fls_AddressType)Length_uo) <=
                   ((Fls_AddressType)(Fls_ConfigTypes_cast[Fls_ModuleIdx_u8].Fls_SectorDescriptor_pcst[ctIndex_u32]
                                                                                        .Fls_SectorStartAddress_u32 +
                                     Fls_ConfigTypes_cast[Fls_ModuleIdx_u8].Fls_TotalSize_u32)))
                {
                    /* Length is correct */
                    stLengthExceeded_b = FALSE;
                }
            }
        }
    }

    /* Check whether both parameters are correct */
    if((stStartFound_b != FALSE) && (stLengthExceeded_b == FALSE))
    {
        stReturn_u8 = E_OK;
    }
    else
    {
        /* Report error to DET */
        Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, ApiId_u8, FLS_E_PARAM_ADDRESS);
    }

    return stReturn_u8;
}

/* FLS_DEV_ERROR_DETECT */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
