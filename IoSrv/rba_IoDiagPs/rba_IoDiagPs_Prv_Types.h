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

/*
***********************************************************************************************************************
*! \rba_comp rba_IoDiagPs
*! @{
***********************************************************************************************************************
*/
#ifndef RBA_IODIAGPS_PRV_TYPES_H
#define RBA_IODIAGPS_PRV_TYPES_H


/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/
/** Signal service usage type */
typedef struct
{
    /** Det service ID. */
    const uint8 xServiceId_u8;
    /** usability information.
     * Bit coded 8-bit value which determines the usability of a function for a specific signal type.
     * Signal type defines of rba_IoDiagPs.h are used to identify the bits.
     * DIO-type signal : bit 0, PWM-type signal : bit 1, CDRV-type signal : bit 2
     * If xSignalUsage_u8 is set to '0' the function can be used for all sort of signal types.
     * If xSignalUsage_u8 is not equal to '0' the single bits have to be checked.
     * Ex: Bits 0 and 1 are set => function can be used for DIO and PWM signal types but not for CDRV signal types.
     */
    const uint8 xSignalUsage_u8;
} rba_IoDiagPs_Prv_xSignalServiceUsage_tst;

/** test pulse function pointer type */
typedef Std_ReturnType (* rba_IoDiagPs_Prv_xTstPlsFunc_tpfct)( uint16 idSignal_u16 );

/** diag info function pointer type */
typedef Std_ReturnType (* rba_IoDiagPs_Prv_xDiagInfoFunc_tpfct)( uint16 idSignal_u16, uint32 * stDiagInfo_pu32  );

/** diag current function pointer type */
typedef Std_ReturnType (* rba_IoDiagPs_Prv_xDiagCrntFunc_tpfct)( uint16 idSignal_u16, uint8 stDiagCrnt_u8  );

/** Combined signal configuration and data type */
typedef struct
{
    rba_IoDiagPs_SigVal_tst * xSigVal_pst;                   /**< pointer to signal workspace */
    rba_IoDiagPs_Prv_xTstPlsFunc_tpfct xTstImp_pfct;         /**< pointer to test pulse function */
    rba_IoDiagPs_Prv_xDiagInfoFunc_tpfct xGetDiagInfo_pfct;  /**< pointer to diag info function */
    rba_IoDiagPs_Prv_xDiagCrntFunc_tpfct xCfgDiagCrnt_pfct;  /**< pointer to diagnosis current function */
    uint16 idIoExtSig_u16;                                   /**< signal id for low level driver API functions */
    Dem_EventIdType idxDemEventIdSCG_u16;                    /**< DEM event id for SCG */
    Dem_EventIdType idxDemEventIdSCB_u16;                    /**< DEM event id for SCB */
    Dem_EventIdType idxDemEventIdOL_u16;                     /**< DEM event id for OL */
    Dem_EventIdType idxDemEventIdOT_u16;                     /**< DEM event id for OT */
    uint8 stCfgStFlgs_u8;                                    /**< Configuration flags */
} rba_IoDiagPs_Prv_dataSrv_tst;

#endif /* RBA_IODIAGPS_PRV_TYPES_H */

/*
*! @}
*/
