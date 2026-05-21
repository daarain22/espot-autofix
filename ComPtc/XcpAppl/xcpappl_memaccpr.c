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
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/


//<BASDKey>
//-----------------------------------------------------------------------------
// COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
// The reproduction, distribution and utilization of this document as well as the communication of its contents to
// others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
// All rights reserved in the event of the grant of a patent, utility model or design.
//-----------------------------------------------------------------------------
// Administrative Information (automatically filled in)
// $Domain____:BASD$
// $Namespace_:\Comp\Xcp$
// $Class_____:C_TPL$
// $Name______:Xcp_MemoryAccessProtection$
// $Variant___:AR40.11.0.0$
// $Revision__:0$
//-----------------------------------------------------------------------------
//</BASDKey>

/**************************************************************************************************/
/*     Include Section                                                                            */
/**************************************************************************************************/

#include "common.h"

#include "xcpappl_pub.h"
#include "xcpappl_inf.h"

#define XCP_START_SEC_CODE_FAST
#include "Xcp_MemMap.h"

#if (XCP_MEMORY_READ_PROTECTION == STD_ON)
/***************************************************************************************************
 * Name:         XcpAppl_MemoryReadProtection
 * Syntax:       uint8 XcpAppl_MemoryReadProtection(const uint8* Address, uint32 Length)
 * Parameters:   Address: Memory start address
 *               Length: Length of reading area
 * Return value: E_OK: access granted
 *               E_NOT_OK: access denied
 *               XCP_NOT_OK_HIDE: access denied, but correct response is sent with data content 0x00
* Description:  Check if is allowed to read from this area
***************************************************************************************************/
Xcp_ErrorCode XcpAppl_MemReadProtection(Xcp_AdrPtrConst Address, uint32 Length)
{
    uint16 accessGranted_u16;
    Xcp_ErrorCode retVal_u8 = XCP_NO_ERROR;

    accessGranted_u16 = AccPr_ChkAccPermExt((uint32) Address, Length, ACCPR_ST_READ, (uint16) (1 << ACCPR_DEFAULT));

    if (accessGranted_u16 != ACCPR_OK_DU16)
    {
        retVal_u8 = XCP_ERR_ACCESS_DENIED;
    }

    return (retVal_u8);
}
#endif

#if (XCP_CHECKSUM_TYPE != XCP_CHECKSUM_TYPE_NO_CHECKSUM)
/**
****************************************************************************************************
Check if the requested area is allowed to read for Build Checksum
\param  in    : Address       - Memory start address
\param  in    : Length        - Length of reading area
\return         XCP_NO_ERROR: access granted \n
                XCP_ERR_ACCESS_DENIED: access denied \n
                XCP_NO_ACCESS_HIDE: access denied, but correct response is sent with data content 0x00
***************************************************************************************************/
Xcp_ErrorCode XcpAppl_ChecksumProtection(Xcp_AdrPtrConst Address, uint32 Length)
{
   uint16 accessGranted_u16;
    Xcp_ErrorCode retVal_u8 = XCP_NO_ERROR;

    accessGranted_u16 = AccPr_ChkAccPermExt((uint32) Address, Length, ACCPR_ST_READ, (uint16) (1 << ACCPR_DEFAULT));

    if (accessGranted_u16 != ACCPR_OK_DU16)
    {
        retVal_u8 = XCP_ERR_ACCESS_DENIED;
    }

    return (retVal_u8);
}
#endif /* (XCP_CHECKSUM_TYPE != XCP_CHECKSUM_TYPE_NO_CHECKSUM) */

#if (XCP_MEMORY_WRITE_PROTECTION == STD_ON)
/***************************************************************************************************
* Name:         XcpAppl_MemWriteProtection
* Syntax:       Xcp_ErrorCode XcpAppl_MemWriteProtection(Xcp_AdrPtrConst Address, uint8 Length)
* Parameters:   Address: Memory start address
*               Length: Length of writing area
* Return value: XCP_NO_ERROR: access granted
*               XCP_ERR_ACCESS_DENIED: access denied
* Description:  Check if is allowed to write to this area
***************************************************************************************************/
Xcp_ErrorCode XcpAppl_MemWriteProtection(Xcp_AdrPtrConst Address, uint8 Length)
{
    uint16 accessGranted_u16;
    Xcp_ErrorCode retVal_u8 = XCP_NO_ERROR;

    accessGranted_u16 = AccPr_ChkAccPermExt((uint32) Address, Length, ACCPR_ST_WRITE, (uint16) (1 << ACCPR_DEFAULT));

    if (accessGranted_u16 != ACCPR_OK_DU16)
    {
        retVal_u8 = XCP_ERR_ACCESS_DENIED;
    }

    return (retVal_u8);
}
#endif

#define XCP_STOP_SEC_CODE_FAST
#include "Xcp_MemMap.h"
