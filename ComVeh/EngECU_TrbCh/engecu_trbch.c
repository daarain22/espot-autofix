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
/* global types */
#include "common.h"

/* module interface */
#include "engecu_trbch_inf.h"
#include "engecu_trbch_priv.h"

 /*
 ***************************************************************************************************
 * Local Defines
 ***************************************************************************************************
 */

 /*
 ***************************************************************************************************
 * Local Type definitions
 ***************************************************************************************************
 */

 /*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * EngECU_TrbCh_Proc_Ini
 *
 * Initialisation of all the EngECU messages which are sent from ENGACTR and ENG10 CAN-frame.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_TrbCh_Proc_Ini(void)
{
    /* Initialize the send messages */
    initValueRAM(0              ,&Com_dTrbChDesRawB1);
    initValueRAM(0              ,&Com_dTrbChDesRawB2);

}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * EngECU_TrbCh_Proc
 *
 * Process related to Engine ECU for the calculation of messages of ENGACTR and ENG10 CAN-frame.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void EngECU_TrbCh_Proc(void)
{
    /* check if ENGACTR1 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmTxEna, (uint8)COM_TXFRM_ENGACTR1_BP) != FALSE )
    {
        /* Calculate the Desired raw value of Turbocharger1 */
        Com_dTrbChDesRawB1  = EngECU_TrbCh_TrbChDesRawB1_inl();

        /* Calculate the Desired raw value of Turbocharger2 */
        Com_dTrbChDesRawB2  = EngECU_TrbCh_TrbChDesRawB2_inl();

    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/**
 ***************************************************************************************************
 * EngECU_TrbCh_TrbChDesRawB1_inl
 *
 * The mechanical desired value position for the turbochargers 1 TrbCh_r
 * is converted and updated to CAN raw value Com_dTrbChDesRawB1.
 * If an error is announced over the FId_ComTrbChDesErrB1, then the error value
 * is updated. The switching off demand is sent, if the function identifier
 * FId_ComTrbChShOffB1 is inhibited. The RESET demand is sent, if the
 * function identifier FId_ComTrbChRst is inhibited.
 *
 * \param   void
 * \arg     TrbCh_r                 Actuator setpoint value calculated from ASW
 * \return  void
 * \retval  dTrbChDesRawB1   Desired raw value of Turbocharger1
 * \seealso
 ***************************************************************************************************
 */

static inline uint16 EngECU_TrbCh_TrbChDesRawB1_inl(void)
{
    /* Local variable for Desired raw value of Turbocharger1 */
    uint16 dTrbChDesRawB1;

    /* Check for the Turbocharger RESET demand error*/
    if ( DSM_GetDscPermission(FId_ComTrbChRst) != FALSE )
    {
        /* Check for the Turbocharger1 Switching off demand error */
        if ( DSM_GetDscPermission(FId_ComTrbChShOffB1) != FALSE )
        {
            /* Check for the Turbocharger1 error */
            if ( DSM_GetDscPermission(FId_ComTrbChDesErrB1) != FALSE )
            {
                /* Return the calculated Turbocharger1 Desired raw value */
                dTrbChDesRawB1 = (uint16)Frm_PhyConvINT2CAN(TrbCh_r,
                                                            Frm_0x01_cs32,
                                                            Frm_0x00_cs32,
                                                            FACT_RES_REV,
                                                            COM_FACT_PRC_RES_REV_01);

                /* Limit the calculated Turbocharger1 Desired raw value between 0 and 0x3FC */
                dTrbChDesRawB1 = SrvB_Limit(dTrbChDesRawB1, Frm_0x00_cu32, Frm_0x3FC);
            }
            else
            {
                /* Return the error value for Turbocharger1 Desired raw value */
                dTrbChDesRawB1 = ENGECU_TRBCH_ERRVAL;
            }
        }
        else
        {
            /* Return the Switching off demand for Turbocharger1 Desired raw value */
            dTrbChDesRawB1 = ENGECU_TRBCH_SHOFFVAL;
        }
    }
    else
    {
        /* Return the RESET demand for Turbocharger1 Desired raw value */
        dTrbChDesRawB1 = ENGECU_TRBCH_RSTVAL;
    }

    /* Return the calculated Turbocharger1 Desired raw value */
    return (dTrbChDesRawB1);
}

/**
 ***************************************************************************************************
 * EngECU_TrbCh_TrbChDesRawB2_inl
 *
 * The mechanical desired value position for the turbochargers 2 TrbCh_rB2
 * is converted and updated to CAN raw value Com_dTrbChDesRawB2.
 * Since only single-flow air system is enabled, the CAN raw value
 * Com_dTrbChDesRawB2 is always sent with 0.
 * If an error is announced over the FId_ComTrbChDesErrB2, then the error value
 * is updated. The switching off demand is sent, if the function identifier
 * FId_ComTrbChShOffB2 is inhibited. The RESET demand is sent, if the
 * function identifier FId_ComTrbChRst is inhibited.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  void
 * \seealso
 ***************************************************************************************************
 */

static inline uint16 EngECU_TrbCh_TrbChDesRawB2_inl(void)
{
    /* Return zero as Turbocharger2 Desired raw value */
    return (0);
}
