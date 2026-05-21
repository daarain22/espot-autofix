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
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "rba_BswSrv.h"

/*
 *********************************************************************
 * Defines
 *********************************************************************
 */

/*
 *********************************************************************
 * Variables
 *********************************************************************
 */

/*
 *********************************************************************
 * Functions
 *********************************************************************
 */

#define RBA_BSWSRV_START_SEC_CODE
#include "rba_BswSrv_MemMap.h"
/**
 ***********************************************************************************************************************
 * \brief MemSet with the same parameters as C90-memset
 *
 * This function implements MemSet with the same parameters as C90-memset
 * It Writes 32 bit data, if possible. So it is save to initialize structures which require consistent 32 bit data.
 *
 * \param[in]       void* xDest_pv, sint32 xPattern_u32, uint32 numBytes_u32
 * \return          void*
 ***********************************************************************************************************************
 */

void* rba_BswSrv_MemSet(void* xDest_pv, sint32 xPattern_s32, uint32 numBytes_u32)
{
    /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
    uint32  adDest_u32 = (uint32)xDest_pv;
    uint32* xDest_pu32;
    uint16* xDest_pu16;
    uint8* xDest_pu8;
    uint32 xPattern_u32 = (uint8)xPattern_s32; /* only 8 bits must be used */
    uint32 ctLoop_u32;

    /* only lower 8 bit are used for initialization */
    xPattern_u32 = xPattern_u32 + (xPattern_u32 <<  8u);
    xPattern_u32 = xPattern_u32 + (xPattern_u32 << 16u);

    /* 8 bit leading gap */
    if ((numBytes_u32 >= 1u) && ((adDest_u32 & 0x01u) != 0u))
    {
        /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        xDest_pu8 = (uint8*)adDest_u32;
        numBytes_u32 -= 1u;
        *xDest_pu8 = (uint8)xPattern_u32;
        adDest_u32++;
    }

    /* 16 bit leading gap */
    if ((numBytes_u32 >= 2u) && ((adDest_u32 & 0x02u) != 0u))
    {
        /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        xDest_pu16 = (uint16*)adDest_u32;
        numBytes_u32 -= 2u;
        *xDest_pu16 = (uint16)xPattern_u32;
        adDest_u32 += 2u;
    }

    /* 32 bit set */
    /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
    xDest_pu32 = (uint32*)adDest_u32;
    if (numBytes_u32 >= 4u)
    {
        ctLoop_u32 = numBytes_u32 / 4u;
        numBytes_u32 &= 0x03u;
        do
        {
            *xDest_pu32 = (uint32)xPattern_u32;
            xDest_pu32++;
            ctLoop_u32--;
        } while(ctLoop_u32 > 0u);
    }

    /* 16 bit set */
    /* MISRA RULE 11.4 VIOLATION: cast cannot be avoided here */
    xDest_pu16 = (uint16*)xDest_pu32;
    if (numBytes_u32 >= 2u)
    {
        numBytes_u32 -= 2u;
        *xDest_pu16 = (uint16)xPattern_u32;
        xDest_pu16++;
    }

    /* 8 bit set */
    /* MISRA RULE 11.4 VIOLATION: cast cannot be avoided here */
    xDest_pu8 = (uint8*)xDest_pu16;
    if(numBytes_u32 > 0u)
    {
        *xDest_pu8 = (uint8)xPattern_u32;
    }
    return xDest_pv;
}

#define RBA_BSWSRV_STOP_SEC_CODE
#include "rba_BswSrv_MemMap.h"

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
