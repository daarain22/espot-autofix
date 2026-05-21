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

#ifndef DME_H
#define DME_H

#include "rba_Dme.h"
/*
 ***************************************************************************************************
 * Re-Export Section: include atomic comp header if necessary (this should be an exception)
 ***************************************************************************************************
 */
#include "memlay.h"
#include "rba_Etks.h"

#define Dme_Reset                   rba_Dme_Reset
#define Dme_Read                    rba_Dme_Read
#define Dme_Write                   rba_Dme_Write
#define Dme_BuildChecksumCRC32      rba_Dme_BuildChecksumCrc32
#define Dme_BuildChecksum           rba_Dme_BuildChecksumAdd12
#define Dme_SetCalPage              rba_Dme_SetCalPage
#define Dme_GetCalPage              rba_Dme_GetCalPage
#define Dme_GetState                rba_Dme_GetState
#define Dme_LocateCalData           rba_Dme_LocateCalData
#define Dme_GetAdCalDataByVariant   rba_Dme_GetAdrCalDataByVariant
#define Dme_GetSizeCalData          rba_Dme_GetSizeCalData
#define Dme_GetVariantByIdentifier  rba_Dme_GetVariantByIdentifier
#define Dme_SetDataVariant          rba_Dme_SetDataVariant
#define Dme_Shutdown                rba_Dme_Shutdown
#define Dme_FirstInit               rba_Dme_FirstInit
#define Dme_StartCyclicCalibration  rba_Dme_StartCyclicCalibration
#define Dme_CheckCyclicCalibration  rba_Dme_CheckCyclicCalibration
#define Dme_SetCyclicCalibration    rba_Dme_SetCyclicCalibration
#define Dme_CopyFlashPrepare        rba_Dme_CopyFlashPrepare
#define Dme_Redirect                rba_Dme_Redirect
#define Dme_CopyFlashReadInit       rba_Dme_CopyFlashReadInit
#define Dme_CopyFlashRead           rba_Dme_CopyFlashRead

#define DME_SHUTDOWN                Dme_Shutdown()
#define DME_FIRST_INIT              Dme_FirstInit()
#define Dme_EtkActive               rba_Etks_IsActive

#define DME_PTA_A9_RELATIVE

#define DME_PAGE_0                  RBA_DME_PAGE_0
#define DME_PAGE_1                  RBA_DME_PAGE_1
#define DME_NUM_PAGE                RBA_DME_NUM_PAGE

#define DME_ST_IDLE                 RBA_DME_ST_IDLE
#define DME_ST_FINISHED             RBA_DME_ST_FINISHED
#define DME_ST_REJECTED             RBA_DME_ST_REJECTED
#define DME_ST_OUT_OF_RAM           RBA_DME_ST_OUT_OF_RAM
#define DME_ST_PAGE_NOT_VALID       RBA_DME_ST_PAGE_NOT_VALID
#define DME_ST_BUSY                 RBA_DME_ST_BUSY


LOCAL_INLINE uint32 Dme_OcRamPresent(void);
LOCAL_INLINE uint32 Dme_OcRamPresent(void)
{
    return 0;
}

/* end #ifndef DME_H */
#endif


/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
