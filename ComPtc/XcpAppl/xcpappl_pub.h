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

#ifndef XCPAPPL_PUB_H_
#define XCPAPPL_PUB_H_

/**************************************************************************************************/
/*     Include Section                                                                            */
/**************************************************************************************************/

#include "xcp.h"

/**************************************************************************************************/
/*     External prototypes                                                                        */
/**************************************************************************************************/

/* process prototypes for ecu state detection */
extern void XcpAppl_Actvn_Ini(void);
extern void XcpAppl_Actvn_Proc(void);


/* XCP callback prototypes */
#if (XCP_MEMORY_READ_PROTECTION == STD_ON)
#define XCP_START_SEC_CODE_FAST
#include "Xcp_MemMap.h"
extern Xcp_ErrorCode XcpAppl_MemReadProtection(Xcp_AdrPtrConst Address, uint32 Length);
#define XCP_STOP_SEC_CODE_FAST
#include "Xcp_MemMap.h"
#endif

#if (XCP_CHECKSUM_TYPE != XCP_CHECKSUM_TYPE_NO_CHECKSUM)
#define XCP_START_SEC_CODE_FAST
#include "Xcp_MemMap.h"
extern Xcp_ErrorCode XcpAppl_ChecksumProtection(Xcp_AdrPtrConst Address, uint32 Length);
#define XCP_STOP_SEC_CODE_FAST
#include "Xcp_MemMap.h"
#endif

#if (XCP_MEMORY_WRITE_PROTECTION == STD_ON)
#define XCP_START_SEC_CODE_FAST
#include "Xcp_MemMap.h"
extern Xcp_ErrorCode XcpAppl_MemWriteProtection(Xcp_AdrPtrConst Address, uint8 Length);
#define XCP_STOP_SEC_CODE_FAST
#include "Xcp_MemMap.h"
#endif


#endif /* XCPAPPL_PUB_H_ */
