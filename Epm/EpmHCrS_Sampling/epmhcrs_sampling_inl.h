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

#ifndef  _EPMHCRS_SAMPLING_INL_H
#define  _EPMHCRS_SAMPLING_INL_H                   /* module identifier */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"
#include "epmhcrs_sampling_inf.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_CalcTiActvEdge (void);
LOCAL_INLINE void EpmHCrS_CalcTiInActvEdge (void);
LOCAL_INLINE void EpmHCrS_CalcAgActvEdge (void);
LOCAL_INLINE void EpmHCrS_PutActvStampDG (void);
LOCAL_INLINE void EpmHCrS_PutInactvStampDG (void);
LOCAL_INLINE void EpmHCrS_PutStampsDGI (void);
LOCAL_INLINE void EpmHCrS_RdLastStamp (bool stInActvEdge);


/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */



/*
 ***************************************************************************************************
 * EpmHCrS_CalcTiActvEdge
 *
 * This function calculates the time stamp of actual active edge and the distance to preceding
 * active edge
 *
 * Parameter :      none
 * Return    :      none
 *
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_CalcTiActvEdge (void)
{
    // read the time stamp (24bits)
    uint32 tiActvEdge =  *EpmHCrS_tiGPR0Actv  & 0xFFFFFF;
    // merge two parts together
    tiActvEdge |= (*EpmHCrS_tiTBUBaseActv  & 0x7000000);

    // overflow check between Bit23 => Bit24, Bit24 => Bit25 and Bit25 => Bit26
    if (((*EpmHCrS_tiTBUBaseActv - tiActvEdge) & 0x7FFFFFF) > 0xFFFFFF)
    {
        tiActvEdge = (tiActvEdge - 0x1000000) & 0x7FFFFFF;
    }

    // calculate the edge time considering filter time
    tiActvEdge = (tiActvEdge - EpmHCrS_tiFilDlyActvEdge) & 0x7FFFFFF;

    // check if the time is for counting the 4 bit software counter
    if (tiActvEdge < (EpmHCrS_tiActvEdge & 0x7FFFFFF))
    {
        // add the four bit extension
        EpmHCrS_tiStampExt = (EpmHCrS_tiStampExt + 0x8000000) & 0x7FFFFFFF;
    }

    // merge the time stamp with 4 bit software counter
    tiActvEdge |= EpmHCrS_tiStampExt;

    // calculate the value of Active to Active edge value
    EpmHCrS_tiActv2ActvEdge = (tiActvEdge - EpmHCrS_tiActvEdge) & 0x7FFFFFFF;

    // save the current time stamp in global variable for the next time
    EpmHCrS_tiActvEdge = tiActvEdge;
}


/*
 ***************************************************************************************************
 * EpmHCrS_CalcTiInActvEdge
 *
 * This function calculates the time stamp of the actual inactive edge and the distance between
 * active and passive edge time stamp
 *
 * Parameter : none
 * Return    : none
 *
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_CalcTiInActvEdge (void)
{
    // Calculation of the Time stamp for inactive edge:
    EpmHCrS_tiPasEdge = (*EpmHCrS_tiGPR0InActv - EpmHCrS_tiFilDlyInActvEdge) & 0xFFFFFF;
    // Calculate the value of active to passive edge value
    EpmHCrS_tiActv2PasEdge = (EpmHCrS_tiPasEdge - EpmHCrS_tiActvEdge) & 0xFFFFFF;
}


/*
 ***************************************************************************************************
 * EpmHCrS_CalcAgActvEdge
 *
 * This function calculates the angle stamp of actual active edge
 *
 * Parameter : none
 * Return    : none
 *
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_CalcAgActvEdge (void)
{
    // calculation of Angle stamp for active edges
    EpmHCrS_agActvEdge = (*EpmHCrS_agGPR1Actv & 0xFFFFFF);
}



/*
 ***************************************************************************************************
 * EpmHCrS_PutActvStampDG
 *
 * This function calculates the active edge information (time and angle stamp) for DG
 *
 * Parameter : none
 * Return    : none
 *
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_PutActvStampDG (void)
{
    // calculation of time stamp for active edge
    EpmHCrS_CalcTiActvEdge();

    // calculation of Angle stamp for active edges
    EpmHCrS_CalcAgActvEdge();
}


/*
 ***************************************************************************************************
 * EpmHCrS_PutInactvStampDG
 *
 * This function calculates the inactive edge information (time stamp) for DG
 *
 * Parameter: none
 * Return   : none
 *
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_PutInactvStampDG (void)
 {
    // calculation of time stamp for inactive edge
    EpmHCrS_CalcTiInActvEdge();
}


/*
 ***************************************************************************************************
 * EpmHCrS_PutStampsDGI
 *
 * This function calculates the active and inactive edge information (time and angle stamp) for DGI
 *
 * Parameter : none
 * Return    : none
 *
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_PutStampsDGI (void)
{
    // calculation of time stamp for active edge
    EpmHCrS_CalcTiActvEdge();

    // calculation of time stamp for inactive edge
    EpmHCrS_CalcTiInActvEdge();

    // calculation of Angle stamp for active edges
    EpmHCrS_CalcAgActvEdge();
}




/*
 ***************************************************************************************************
 * EpmHCrS_RdLastStamp
 *
 * This function reads the time and angle stamp of the current edge
 * (this function will be called in interrupt handler when the stamps should be read before
 * activation of normal interrupt cycles of DMA)
 *
 * Parameter: none
 * Return   : none
 *
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_RdLastStamp (bool stInActvEdge)
{
    if (stInActvEdge) // read time/angle stamps from hardware into DMA-RAM cells of inactive edge
    {
        // read actual TBU_CH0_BASE value
        *EpmHCrS_tiTBUBaseInActv = (uint32)(GTM.TBU_CH0_BASE);
        // read actual time stamp from GPR0 register of TIM cell
        *EpmHCrS_tiGPR0InActv    = (uint32)(EpmHCrS_TimPtr->GPR0);
        // read actual angle stamp from GPR1 register of TIM cell
        *EpmHCrS_agGPR1InActv    = (uint32)(EpmHCrS_TimPtr->GPR1);
    }
    else // read time/angle stamps from hardware into DMA-RAM cells of active edge
    {
        // read actual TBU_CH0_BASE value
        *EpmHCrS_tiTBUBaseActv   = (uint32)(GTM.TBU_CH0_BASE);
        // read actual time stamp from GPR0 register of TIM cell
        *EpmHCrS_tiGPR0Actv      = (uint32)(EpmHCrS_TimPtr->GPR0);
        // read actual angle stamp from GPR1 register of TIM cell
        *EpmHCrS_agGPR1Actv      = (uint32)(EpmHCrS_TimPtr->GPR1);
    }
}

#endif  // _EPMHCRS_SAMPLING_INL_H
