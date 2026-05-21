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
</RBHead>*/

/*!
 * \rba_comp rba_Byp
 *  @{
 */

#include "rba_Distab.h"
#include "rba_Svbb.h"
#include "rba_BswSrv.h"
#include "rba_Byp.h"
#include "Mfx.h"
#include "rba_Byp_rba_BypDrv.h"
#include "rba_BypDrv_Prv.h"

#if (RBA_BYP_ETK_ENABLE == 1)
#include "rba_Etks.h"
#endif

#if (RBA_BYP_VX1000_ENABLE != 0)
#include "VX1000.h"
#endif

#if (RBA_BYP_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
#endif


#if (RBA_BYP_ENABLE != 0)

#define  RBA_BYP_START_SEC_CODE
#include "rba_Byp_MemMap.h"

/**
 *********************************************************************
 * rba_BypDrv_Adds16 - Bypass driver function to add 16 bit unsigned integer data
 *
 * Function returns bypassed value. The original value is returned, when no bypass is active
 * When both internal and external bypass are active, the value calculated by the external bypass
 * is used. Function name must not be called directly. It must always called through the
 * corresponding macro in byp_auto_conf.h
 * Public function declared in bypdrv_pub.h
 *
 * \param   Pointer of Byp_TabStruct1 to _bypass.Vector/Channel (address of vector, channel table element)
 * \param   variable to be bypassed
 * \param   minimum result value
 * \param   maximum result value
 * \return  bypassed result
 * \retval
 * \seealso
 * \usedresources
 *********************************************************************
 */
sint16 rba_BypDrv_Adds16(
                                sint16 xValue_s16,
                                sint16 xMin_s16,
                                sint16 xMax_s16
                                #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                , volatile const rba_BypEtk_TabStructImpl_tst* const EtkVectorChannelTable_cpvcs
                                #endif
                                #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                , const uint32 idxHookTable_cu32
                                #endif
                             )
{
    uint32 stEcuGlobal_u32;

    sint16 xSum_s16;        // return value
    xSum_s16 = xValue_s16;

    stEcuGlobal_u32 = rba_Byp_stEcuGlobal;
    RBA_BSWSRV_PARAM_UNUSED(stEcuGlobal_u32);

    #if (RBA_BYP_XCP_ENABLE != 0)
    {
        if((stEcuGlobal_u32 & (1uL<<(uint32)rba_BypDrv_stPosXcpActive_e))  == (1uL<<(uint32)rba_BypDrv_stPosXcpActive_e) )
        {
            sint16 Value_s16;
            /* external bypass is active: replace value                                       */
            //Value_s16 = (sint16)Xcp_CanGetBypValue(idxHookTable_cu32, 0);
            // Vector XCP:
            #if (RBA_BYP_VX1000_ENABLE != 0)
            Value_s16 = (sint16)VX1000_BYPASS_HBB_GETVAL_16(idxHookTable_cu32, 0);
            xSum_s16 = Mfx_Add_s16s16_s16(Value_s16, xSum_s16);
            xSum_s16 = Mfx_Limit_s16(xSum_s16, xMin_s16, xMax_s16);
            #endif
        }
    }
    /* RBA_BYP_XCP_ENABLE */
    #endif

    #if (RBA_BYP_INT_ENABLE != 0)
    if( (stEcuGlobal_u32 & (1uL<<(uint32)rba_BypDrv_stPosIntActive_e) ) == (1uL<<(uint32)rba_BypDrv_stPosIntActive_e)  )
    {
        /* Is this hook selected for internal bypass ? */
        /* check, if internal Bypass shall be performed for this Hook */
        uint32 idx_u32;
        for (idx_u32=0; (idx_u32 < RBA_BYPINT_NUMFUNC) && (rba_BypInt_Hook_KWB[idx_u32] != idxHookTable_cu32); idx_u32 ++)
        {
           // do nothing (check is done in line above) ;
        }

        if (idx_u32 < RBA_BYPINT_NUMFUNC)
        {
            /* Hook is selected --> Get address of Function Pointer */
            /* Check, for illegal address. May be skipped with next delivery! */
            if (rba_BypInt_adFunc_KWB[idx_u32] != NULL_PTR)
            {
                sint16 Value_s16;

                /* MISRA RULE 11.1 VIOLATION: Cast of function pointer-type is necessary */
                sint16 (* const Current_pfn)(uint8 value_u8) = (sint16 (*)(uint8 value_u8))rba_BypInt_adFunc_KWB[idx_u32];
                /* internal bypass is active: add value                                       */
                Value_s16 = Current_pfn(0);

                xSum_s16 = Mfx_Add_s16s16_s16(Value_s16, xSum_s16);
                xSum_s16 = Mfx_Limit_s16(xSum_s16, xMin_s16, xMax_s16);
            }
        }
    }
    /* RBA_BYP_INT_ENABLE */
    #endif

    #if (RBA_BYP_ETK_ENABLE != 0)
    /* Function is only called, if ETK-S is active,
       Otherwise it would be not ensured, that vector and channel have valid values */
    if(rba_Etks_IsActive() != 0uL)
    {
        uint32                         Vector_u32;
        volatile const rba_BypEtk_TabStructImpl_tst* VectorChannelTable_pvcs;

        VectorChannelTable_pvcs = EtkVectorChannelTable_cpvcs;

        #if (RBA_BYPETK_DISTAB_VERSION == 17)
        Vector_u32             = VectorChannelTable_pvcs->Vector_u16;
        #else
        Vector_u32             = VectorChannelTable_pvcs->Vector_u8;
        #endif
        /* Is this Hook configured for ETK-Bypass */
        if(Vector_u32 != 0UL)
        {
            uint32        Channel_u32;

            #if (RBA_BYPETK_DISTAB_VERSION == 17)

            if (rba_SvbbEtk_isActive() != 0uL)
            {
                sint16 Value_s16;

                Channel_u32 = VectorChannelTable_pvcs->Channel_u16;
                Value_s16 = (sint16) rba_SvbbEtk_GetHbbValue16(Channel_u32,Vector_u32,0);
                xSum_s16  = Mfx_Add_s16s16_s16(Value_s16, xSum_s16);
                xSum_s16  = Mfx_Limit_s16(xSum_s16, xMin_s16, xMax_s16);
            }
            #else
            /* RBA_BYPETK_DISTAB_VERSION != 17 */
            Channel_u32 = VectorChannelTable_pvcs->Channel_u8;

            if( (stEcuGlobal_u32 & (1uL<<(uint32)rba_BypDrv_stPosEtkActive_e)) == (1uL<<(uint32)rba_BypDrv_stPosEtkActive_e))
            {
                const rba_Distab_BypRead_tun* BypRead_pcun;
                sint16 Value_s16;

                /* Channel_u32 defines the used Bypass-Raster */
                /* In ECU it is starting with 0, in A2L-File it is starting with 32 */
                Channel_u32 = RBA_BYPETK_CHANNEL_OFFSET - Channel_u32;

                /* MISRA RULE 21.1 VIOLATION: Misra doesn't know value of Channel_u32            */
                BypRead_pcun = rba_Distab_BypReadInfo_cast[Channel_u32].BypRead_pcun;
                /* check counter of this raster, if first or second bypass page is valid */
                if(((uint32)BypRead_pcun->ctPage_u8 & 0x01UL) == 0UL)
                {   /* second page is the activ bypass data page                              */
                    Vector_u32 += (uint32)rba_Distab_BypReadInfo_cast[Channel_u32].numBytesPage_u16;
                }
                /* MR12 RULE 11.5 VIOLATION: Cast is necessary */
                Value_s16 = *( (const sint16*) ((const void*)&(BypRead_pcun->ReadBuffer_au8[Vector_u32])));

                xSum_s16 = Mfx_Add_s16s16_s16(Value_s16, xSum_s16);
                xSum_s16 = Mfx_Limit_s16(xSum_s16, xMin_s16, xMax_s16);
            }
            /* (RBA_BYPETK_DISTAB_VERSION == 17) */
            #endif
        }
    }
    /* RBA_BYP_ETK_ENABLE                                         */
    #endif

    return xSum_s16;
}

#define  RBA_BYP_STOP_SEC_CODE
#include "rba_Byp_MemMap.h"

/* (RBA_BYP_ENABLE != 0) */
#endif


/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
