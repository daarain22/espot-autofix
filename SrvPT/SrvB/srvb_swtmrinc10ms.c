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


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "srvb_inf.h"


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

sint32 SrvB_tiSWTmrS32 = 1;
sint16 SrvB_tiSWTmrS16 = 1;
uint8 SrvB_tiSWTmr100msU8 = 1u;
uint8 SrvB_tiSWTmr10msU8 = 1u;
uint8 SrvB_tiTmpTmrU8;


/*
 ***************************************************************************************************
 * Processes
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * initialization of SW-Timer.
 *
 * initialization of the (running) reference timers. Reference timers have to be initialized with
 * a positive value (not zero!)
 *
 * \param   void
 * \return  void
 * \seealso srvb_swtmr.h
 *
 ***************************************************************************************************
 */

void SrvB_SWTmrInc_10ms_Ini( void )
{
    return;

}


/**
 ***************************************************************************************************
 * Process to increment the (running) reference SW-Timers.
 *
 * Process has to be scheduled in a 10 ms Task.
 * The value 0 is avoided since it means that the timer is stopped.
 * Only positive values are allowed for the reference timers (otherwise we'll get overflow problems)
 * in the SrvB_DiffSWTmr functions.
 *
 * \param   void
 * \return  void
 * \seealso srvb_swtmr.h
 *
 ***************************************************************************************************
 */

void SrvB_SWTmrInc_10ms_Proc( void )
{
    /* locals */
    sint32 tiTmrS32; /* local 32-bit reference timer */

    uint8 tiTmpU8;
    uint32 tiTmrU32;

    /*--- increment 8-bit 100ms reference timer --------------------------------------------------*/

    tiTmpU8 = SrvB_tiTmpTmrU8;
    tiTmpU8++;
    /*--- increment 8-bit 100ms only evry 10th time ----------------------------------------------*/
    if(tiTmpU8 >= 10u)
    {
        tiTmpU8 = 0u;
        /* force correct 16-bit signed overflow behavior - only positve values are allowed */
        tiTmrU32 = SrvB_tiSWTmr100msU8;
        tiTmrU32++;

        /* if 0x100 is reached than reset reference timer to 1,  MAXUINT8 = 255 */
        if( tiTmrU32 > 255u  )
        {
            tiTmrU32 = 1u;
        }
        SrvB_tiSWTmr100msU8 = (uint8)tiTmrU32;
    }
    SrvB_tiTmpTmrU8 = tiTmpU8;

    /*--- increment 8-bit 10ms reference timer --------------------------------------------------*/

    /* force correct 16-bit signed overflow behavior - only positve values are allowed */

    tiTmrU32 = SrvB_tiSWTmr10msU8;
    tiTmrU32++;

    /* if MINSINT16 is reached than reset reference timer to 1, MAXUINT8 = 255*/
    if( tiTmrU32 > 255u  )
    {
        tiTmrU32 = 1u;
    }
    SrvB_tiSWTmr10msU8 = (uint8)tiTmrU32;

    /*--- increment 16-bit reference timer -------------------------------------------------------*/

    /* force correct 16-bit signed overflow behavior - only positve values are allowed */

    tiTmrU32 = (uint32)SrvB_tiSWTmrS16;
    tiTmrU32++;

    /* if MINSINT16 is reached than reset reference timer to 1 MAXSINT16 = 32767*/
    if( tiTmrU32 > 32767u  )
    {
        tiTmrU32 = 1u;
    }

    /* set reference time to new value */
    SrvB_tiSWTmrS16 = (sint16)tiTmrU32;


    /*--- increment 32-bit reference timer -------------------------------------------------------*/

    /* force correct 32-bit signed overflow behavior - only positve values are allowed */

    tiTmrS32 = SrvB_tiSWTmrS32;
    tiTmrS32++;

    /* if MINSINT32 is reached than reset reference timer to 1 */
    if( tiTmrS32 < 0 )
    {
        tiTmrS32 = 1;
    }

    /* set reference timer to new value */
    SrvB_tiSWTmrS32 = tiTmrS32;

    return;

}
